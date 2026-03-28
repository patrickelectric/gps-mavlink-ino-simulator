#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <ArduinoOTA.h>

#include "c_library_v2/common/mavlink.h"

#include "display.h"
#include "status_screen.h"
#include "web_content.h"
#include "wifi_credentials.h"

constexpr uint32_t MAVLINK_BAUD = 57600;
constexpr uint8_t SYSTEM_ID = 1;
constexpr uint8_t COMPONENT_ID = MAV_COMP_ID_AUTOPILOT1;

// Florianopolis, Brazil
double latitude = -27.5954;
double longitude = -48.5480;

WebServer server(80);
StatusScreen* status_screen = nullptr;

void send_heartbeat() {
    static uint32_t last = 0;
    if (millis() - last < 1000) return;
    last = millis();

    mavlink_message_t msg;
    uint8_t buf[MAVLINK_MAX_PACKET_LEN];
    mavlink_msg_heartbeat_pack(
        SYSTEM_ID, COMPONENT_ID, &msg,
        MAV_TYPE_GROUND_ROVER, MAV_AUTOPILOT_GENERIC,
        MAV_MODE_FLAG_MANUAL_INPUT_ENABLED, 0, MAV_STATE_ACTIVE
    );
    uint16_t len = mavlink_msg_to_send_buffer(buf, &msg);
    Serial.write(buf, len);
}

void send_gps_raw_int() {
    static uint32_t last = 0;
    if (millis() - last < 200) return;
    last = millis();

    mavlink_message_t msg;
    uint8_t buf[MAVLINK_MAX_PACKET_LEN];

    int32_t lat_e7 = static_cast<int32_t>(latitude * 1e7);
    int32_t lon_e7 = static_cast<int32_t>(longitude * 1e7);

    mavlink_msg_gps_raw_int_pack(
        SYSTEM_ID, COMPONENT_ID, &msg,
        static_cast<uint64_t>(micros()),
        GPS_FIX_TYPE_3D_FIX,
        lat_e7, lon_e7,
        0,          // alt (mm MSL)
        100,        // eph (HDOP * 100)
        100,        // epv (VDOP * 100)
        0,          // vel (cm/s)
        0,          // cog (cdeg)
        10,         // satellites_visible
        0,          // alt_ellipsoid
        50,         // h_acc (mm)
        50,         // v_acc (mm)
        0,          // vel_acc (mm)
        0,          // hdg_acc (degE5)
        0           // yaw (cdeg)
    );
    uint16_t len = mavlink_msg_to_send_buffer(buf, &msg);
    Serial.write(buf, len);
}

void send_global_position_int() {
    static uint32_t last = 0;
    if (millis() - last < 200) return;
    last = millis();

    mavlink_message_t msg;
    uint8_t buf[MAVLINK_MAX_PACKET_LEN];

    int32_t lat_e7 = static_cast<int32_t>(latitude * 1e7);
    int32_t lon_e7 = static_cast<int32_t>(longitude * 1e7);

    mavlink_msg_global_position_int_pack(
        SYSTEM_ID, COMPONENT_ID, &msg,
        millis(),
        lat_e7, lon_e7,
        0,      // alt (mm MSL)
        0,      // relative_alt (mm)
        0, 0, 0, // vx, vy, vz (cm/s)
        UINT16_MAX // hdg unknown
    );
    uint16_t len = mavlink_msg_to_send_buffer(buf, &msg);
    Serial.write(buf, len);
}

void setup_wifi(StatusScreen& screen) {
    screen.showConnecting(WIFI_SSID);

    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    int attempts = 0;
    while (WiFi.status() != WL_CONNECTED && attempts < 40) {
        delay(500);
        attempts++;
    }

    if (WiFi.status() == WL_CONNECTED) {
        screen.showConnected(WIFI_SSID, WiFi.localIP().toString().c_str());
    } else {
        screen.showConnectionFailed(WIFI_SSID);
    }
}

void setup_webserver() {
    server.on("/", HTTP_GET, []() {
        server.send_P(200, "text/html", INDEX_HTML);
    });

    server.on("/api/position", HTTP_GET, []() {
        String json = "{\"lat\":" + String(latitude, 7) + ",\"lng\":" + String(longitude, 7) + "}";
        server.send(200, "application/json", json);
    });

    server.on("/api/position", HTTP_POST, []() {
        if (server.hasArg("plain")) {
            String body = server.arg("plain");
            int lat_idx = body.indexOf("\"lat\":");
            int lng_idx = body.indexOf("\"lng\":");
            if (lat_idx >= 0 && lng_idx >= 0) {
                latitude = body.substring(lat_idx + 6).toDouble();
                longitude = body.substring(lng_idx + 6).toDouble();
            }
        }
        String json = "{\"lat\":" + String(latitude, 7) + ",\"lng\":" + String(longitude, 7) + "}";
        server.send(200, "application/json", json);
    });

    server.begin();
}

void setup() {
    Serial.begin(MAVLINK_BAUD);

    auto& display = Display::instance();
    display.begin();

    static StatusScreen screen(display);
    status_screen = &screen;

    setup_wifi(screen);

    ArduinoOTA.onStart([]() {
        status_screen->showOtaStarted();
    });
    ArduinoOTA.onProgress([](unsigned int progress, unsigned int total) {
        status_screen->showOtaProgress(progress * 100 / total);
    });
    ArduinoOTA.onEnd([]() {
        status_screen->showOtaComplete();
    });
    ArduinoOTA.onError([](ota_error_t error) {
        const char* msg = "Unknown";
        switch (error) {
            case OTA_AUTH_ERROR:    msg = "Auth Failed";    break;
            case OTA_BEGIN_ERROR:   msg = "Begin Failed";   break;
            case OTA_CONNECT_ERROR: msg = "Connect Failed"; break;
            case OTA_RECEIVE_ERROR: msg = "Receive Failed"; break;
            case OTA_END_ERROR:     msg = "End Failed";     break;
        }
        status_screen->showOtaError(msg);
    });
    ArduinoOTA.begin();

    setup_webserver();
}

void loop() {
    ArduinoOTA.handle();
    server.handleClient();

    send_heartbeat();
    send_gps_raw_int();
    send_global_position_int();
}
