#pragma once

const char INDEX_HTML[] PROGMEM = R"rawliteral(<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>GPS MAVLink Simulator</title>
<link rel="stylesheet" href="https://unpkg.com/leaflet@1.9/dist/leaflet.css" />
<script src="https://unpkg.com/leaflet@1.9/dist/leaflet.js"></script>
<style>
  * { margin: 0; padding: 0; box-sizing: border-box; }
  body { font-family: system-ui, sans-serif; background: #1a1a2e; color: #e0e0e0; }
  #map { width: 100%; height: 65vh; }
  .controls {
    padding: 16px;
    display: flex; flex-wrap: wrap; gap: 12px;
    align-items: center; justify-content: center;
    background: #16213e;
  }
  .controls label { font-size: 14px; color: #a0a0c0; }
  .controls input {
    width: 140px; padding: 6px 10px;
    border: 1px solid #334; border-radius: 6px;
    background: #0f3460; color: #e0e0e0; font-size: 14px;
  }
  .controls button {
    padding: 8px 20px; border: none; border-radius: 6px;
    background: #e94560; color: #fff; font-size: 14px;
    cursor: pointer; font-weight: 600;
  }
  .controls button:hover { background: #c73650; }
  .info {
    text-align: center; padding: 10px;
    font-size: 13px; color: #7a7aaa; background: #0f0f23;
  }
</style>
</head>
<body>
<div id="map"></div>
<div class="controls">
  <label>Lat:</label>
  <input type="number" id="lat" step="0.0001" />
  <label>Lng:</label>
  <input type="number" id="lng" step="0.0001" />
  <button onclick="setFromInputs()">Set Position</button>
</div>
<div class="info">
  Click on the map or drag the marker to change position.
  MAVLink GPS data is sent over serial at 57600 baud.
</div>
<script>
const DEFAULT_LAT = -27.5954;
const DEFAULT_LNG = -48.5480;

const map = L.map('map').setView([DEFAULT_LAT, DEFAULT_LNG], 14);
L.tileLayer('https://{s}.tile.openstreetmap.org/{z}/{x}/{y}.png', {
  attribution: '&copy; OpenStreetMap contributors',
  maxZoom: 19
}).addTo(map);

const marker = L.marker([DEFAULT_LAT, DEFAULT_LNG], { draggable: true }).addTo(map);
document.getElementById('lat').value = DEFAULT_LAT;
document.getElementById('lng').value = DEFAULT_LNG;

function updatePosition(lat, lng) {
  marker.setLatLng([lat, lng]);
  document.getElementById('lat').value = lat.toFixed(6);
  document.getElementById('lng').value = lng.toFixed(6);
  fetch('/api/position', {
    method: 'POST',
    headers: { 'Content-Type': 'application/json' },
    body: JSON.stringify({ lat, lng })
  });
}

map.on('click', function(e) {
  updatePosition(e.latlng.lat, e.latlng.lng);
});

marker.on('dragend', function(e) {
  const pos = e.target.getLatLng();
  updatePosition(pos.lat, pos.lng);
});

function setFromInputs() {
  const lat = parseFloat(document.getElementById('lat').value);
  const lng = parseFloat(document.getElementById('lng').value);
  if (!isNaN(lat) && !isNaN(lng)) {
    updatePosition(lat, lng);
    map.setView([lat, lng]);
  }
}

setInterval(async () => {
  try {
    const res = await fetch('/api/position');
    const data = await res.json();
    marker.setLatLng([data.lat, data.lng]);
    document.getElementById('lat').value = data.lat.toFixed(6);
    document.getElementById('lng').value = data.lng.toFixed(6);
  } catch (_) {}
}, 2000);
</script>
</body>
</html>
)rawliteral";
