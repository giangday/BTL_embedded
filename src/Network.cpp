// #include "Network.h"
// #include <WiFi.h>
// #include <WebServer.h>
// #include "Storage.h"
// #include "Sensors.h"
// #include <ArduinoJson.h>

// WebServer server(80);
// bool _isApMode = true;

// // HTML String (Giữ nguyên)
// const char index_html[] PROGMEM = R"raw(
// <!DOCTYPE html><html><head><meta name="viewport" content="width=device-width, initial-scale=1">
// <title>IoT Config</title>
// <style>
//     body{font-family:Arial;margin:20px;background:#f0f2f5}
//     .container{max-width:600px;margin:auto}
//     .card{background:white;padding:20px;margin-bottom:15px;border-radius:10px;box-shadow:0 2px 4px rgba(0,0,0,0.1)}
//     h3{margin-top:0;color:#007BFF}
//     label{display:block;margin-top:10px;font-weight:bold}
//     input[type=text],input[type=password],input[type=number]{width:100%;padding:8px;margin-top:5px;border:1px solid #ddd;border-radius:4px;box-sizing:border-box}
//     button{background:#007BFF;color:white;border:none;padding:12px;width:100%;border-radius:5px;cursor:pointer;margin-top:15px;font-size:16px}
//     button:hover{background:#0056b3}
//     .row{display:flex;gap:10px}
//     .col{flex:1}
// </style>
// </head><body>
// <div class="container">
//     <h2 style="text-align:center">ESP32 IoT Settings</h2>
    
//     <div class="card">
//         <h3>Status Monitor</h3>
//         <p>Temp: <b id="val_t">--</b> °C | Hum: <b id="val_h">--</b> %</p>
//         <p>Soil: <b id="val_s">--</b> % | Relay: <b id="val_r">--</b></p>
//         <button onclick="toggleRelay()">Toggle Relay</button>
//     </div>

//     <form action="/save" method="POST">
//         <div class="card"><h3>General</h3>
//             <label>Device ID:</label><input type="text" name="dev_id" id="dev_id">
//             <label>Cycle (ms):</label><input type="number" name="cycle" id="cycle">
//             <label style="margin-top:15px"><input type="checkbox" name="auto" id="auto"> Enable Auto Mode</label>
//         </div>

//         <div class="card"><h3>Thresholds</h3>
//             <div class="row">
//                 <div class="col"><label>Soil Min:</label><input type="number" name="s_min" id="s_min"></div>
//                 <div class="col"><label>Soil Max:</label><input type="number" name="s_max" id="s_max"></div>
//             </div>
//             <div class="row">
//                 <div class="col"><label>Temp Min:</label><input type="number" name="t_min" id="t_min"></div>
//                 <div class="col"><label>Temp Max:</label><input type="number" name="t_max" id="t_max"></div>
//             </div>
//             <div class="row">
//                 <div class="col"><label>Hum Min:</label><input type="number" name="h_min" id="h_min"></div>
//                 <div class="col"><label>Hum Max:</label><input type="number" name="h_max" id="h_max"></div>
//             </div>
//         </div>

//         <div class="card"><h3>WiFi</h3>
//             <label>SSID:</label><input type="text" name="ssid" id="ssid">
//             <label>Password:</label><input type="password" name="pass">
//         </div>
//         <button type="submit">Save & Reboot</button>
//     </form>
// </div>
// <script>
// function fetchD() {
//     fetch('/data').then(r=>r.json()).then(d=>{
//         if(document.activeElement.tagName !== "INPUT") {
//             document.getElementById('dev_id').value=d.id;
//             document.getElementById('cycle').value=d.cycle;
//             document.getElementById('ssid').value=d.ssid;
//             document.getElementById('auto').checked=d.auto;
            
//             document.getElementById('s_min').value=d.s_min; document.getElementById('s_max').value=d.s_max;
//             document.getElementById('t_min').value=d.t_min; document.getElementById('t_max').value=d.t_max;
//             document.getElementById('h_min').value=d.h_min; document.getElementById('h_max').value=d.h_max;
//         }
//         document.getElementById('val_t').innerText=d.cur_t;
//         document.getElementById('val_h').innerText=d.cur_h;
//         document.getElementById('val_s').innerText=d.cur_s;
//         document.getElementById('val_r').innerText=d.relay?"ON":"OFF";
//     });
// }
// function toggleRelay() { fetch('/toggle').then(r => fetchD()); }
// fetchD(); setInterval(fetchD, 2000);
// </script></body></html>
// )raw";

// // --- [QUAN TRỌNG] Định nghĩa hàm handleToggle PHẢI có nội dung ---
// void handleToggle() {
//     toggleRelay(); // Gọi hàm bên Sensors.cpp
//     needPushToFirebase = true;
//     server.send(200, "text/plain", "OK");
// }

// void handleRoot() { server.send(200, "text/html", index_html); }

// void handleData() {
//     JsonDocument doc;
//     doc["id"] = sysConfig.device_id;
//     doc["cycle"] = sysConfig.data_cycle;
//     doc["ssid"] = sysConfig.wifi_ssid;
//     doc["auto"] = sysConfig.auto_enable;
    
//     doc["s_min"] = sysConfig.soil_min; doc["s_max"] = sysConfig.soil_max;
//     doc["t_min"] = sysConfig.temp_min; doc["t_max"] = sysConfig.temp_max;
//     doc["h_min"] = sysConfig.humi_min; doc["h_max"] = sysConfig.humi_max;

//     doc["cur_t"] = currentData.temp;
//     doc["cur_h"] = currentData.hum;
//     doc["cur_s"] = currentData.soil;
//     doc["relay"] = currentData.relay_state ? 1 : 0;
    
//     String json; serializeJson(doc, json);
//     server.send(200, "application/json", json);
// }
// void handleSave() {
//     if(server.hasArg("dev_id")) sysConfig.device_id = server.arg("dev_id");
//     if(server.hasArg("cycle")) sysConfig.data_cycle = server.arg("cycle").toInt();
//     if(server.hasArg("ssid")) sysConfig.wifi_ssid = server.arg("ssid");
//     if(server.hasArg("pass")) sysConfig.wifi_pass = server.arg("pass");
//     sysConfig.auto_enable = server.hasArg("auto");

//     if(server.hasArg("s_min")) sysConfig.soil_min = server.arg("s_min").toInt();
//     if(server.hasArg("s_max")) sysConfig.soil_max = server.arg("s_max").toInt();
//     if(server.hasArg("t_min")) sysConfig.temp_min = server.arg("t_min").toInt();
//     if(server.hasArg("t_max")) sysConfig.temp_max = server.arg("t_max").toInt();
//     if(server.hasArg("h_min")) sysConfig.humi_min = server.arg("h_min").toInt();
//     if(server.hasArg("h_max")) sysConfig.humi_max = server.arg("h_max").toInt();

//     saveConfig();
//     server.send(200, "text/html", "<h1>Saved! Rebooting...</h1>");
//     delay(1000);
//     ESP.restart();
// }

// void handleScan() {
//     int n = WiFi.scanNetworks();
//     JsonDocument doc;
//     JsonArray arr = doc.to<JsonArray>();
//     for(int i=0; i<n; ++i) arr.add(WiFi.SSID(i));
//     String json; serializeJson(doc, json);
//     server.send(200, "application/json", json);
// }

// // --- Hàm initNetwork (Viết cuối cùng) ---
// void initNetwork() {
//     // Chỉ đăng ký Route, KHÔNG kết nối WiFi ở đây (vì wifiTask trong main.cpp đã làm)
//     server.on("/", handleRoot);
//     server.on("/data", handleData);
//     server.on("/save", HTTP_POST, handleSave);
//     server.on("/scan", handleScan);
//     server.on("/toggle", handleToggle); // handleToggle đã được viết ở trên
    
//     server.begin();
//     Serial.println("WebServer Routes initialized.");
// }

// void handleNetworkLoop() {
//     server.handleClient();
// }

// bool isApMode() { return _isApMode; }





#include "Network.h"
#include <WiFi.h>
#include <WebServer.h>
#include "Storage.h"
#include "Sensors.h"
#include <ArduinoJson.h>
#include "Firebase.h" // Cần include để gọi hàm push config

WebServer server(80);
bool _isApMode = true;


// --- GIAO DIỆN DASHBOARD---
const char index_html[] PROGMEM = R"raw(
<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0, maximum-scale=1.0, user-scalable=no">
    <title>Smart Garden Config</title>
    <style>
        :root {
            --primary: #00C853;
            --primary-dark: #009624;
            --bg: #F0F2F5;
            --card-bg: #ffffff;
            --text: #333;
            --text-light: #666;
            --shadow: 0 4px 6px -1px rgba(0,0,0,0.1), 0 2px 4px -1px rgba(0,0,0,0.06);
        }
        * { box-sizing: border-box; margin: 0; padding: 0; font-family: -apple-system, BlinkMacSystemFont, "Segoe UI", Roboto, Helvetica, Arial, sans-serif; }
        body { background: var(--bg); color: var(--text); padding: 20px 10px; }
        .container { max-width: 500px; margin: 0 auto; }
        header { text-align: center; margin-bottom: 25px; }
        h1 { font-size: 24px; font-weight: 800; color: var(--primary-dark); margin-bottom: 5px; }
        p.subtitle { color: var(--text-light); font-size: 14px; }
        .card { background: var(--card-bg); border-radius: 16px; padding: 20px; margin-bottom: 20px; box-shadow: var(--shadow); }
        .card-header { font-size: 16px; font-weight: 700; margin-bottom: 15px; display: flex; align-items: center; gap: 8px; color: #444; border-bottom: 1px solid #eee; padding-bottom: 10px;}
        .stat-grid { display: grid; grid-template-columns: 1fr 1fr; gap: 12px; }
        .stat-item { background: #f8f9fa; padding: 15px; border-radius: 12px; text-align: center; border: 1px solid #eee; transition: transform 0.2s; }
        .stat-item:active { transform: scale(0.98); }
        .stat-icon { font-size: 24px; margin-bottom: 5px; display: block; }
        .stat-value { font-size: 20px; font-weight: 800; color: var(--text); }
        .stat-label { font-size: 12px; color: var(--text-light); text-transform: uppercase; letter-spacing: 0.5px; }
        .stat-item.active { border-color: var(--primary); background: #e8f5e9; }
        .stat-item.active .stat-value { color: var(--primary-dark); }
        label { display: block; font-size: 13px; font-weight: 600; margin-bottom: 6px; color: #555; }
        input[type="text"], input[type="number"], input[type="password"] {
            width: 100%; padding: 12px; border: 1px solid #ddd; border-radius: 8px; font-size: 16px; transition: border 0.3s; background: #fafafa;
        }
        input:focus { border-color: var(--primary); outline: none; background: #fff; }
        .row { display: flex; gap: 12px; margin-bottom: 15px; }
        .col { flex: 1; }
        .toggle-wrapper { display: flex; align-items: center; justify-content: space-between; background: #f1f3f4; padding: 12px; border-radius: 10px; }
        .switch { position: relative; display: inline-block; width: 50px; height: 26px; }
        .switch input { opacity: 0; width: 0; height: 0; }
        .slider { position: absolute; cursor: pointer; top: 0; left: 0; right: 0; bottom: 0; background-color: #ccc; transition: .4s; border-radius: 34px; }
        .slider:before { position: absolute; content: ""; height: 20px; width: 20px; left: 3px; bottom: 3px; background-color: white; transition: .4s; border-radius: 50%; }
        input:checked + .slider { background-color: var(--primary); }
        input:checked + .slider:before { transform: translateX(24px); }
        button {
            width: 100%; padding: 14px; border: none; border-radius: 10px;
            background: linear-gradient(135deg, var(--primary), var(--primary-dark));
            color: white; font-size: 16px; font-weight: 700; cursor: pointer;
            box-shadow: 0 4px 15px rgba(0, 200, 83, 0.3); transition: transform 0.2s, box-shadow 0.2s;
        }
        button:active { transform: translateY(2px); box-shadow: none; }
        button.secondary { background: #fff; color: #555; border: 1px solid #ddd; box-shadow: none; margin-top: 10px; }
        #wifi-container { max-height: 200px; overflow-y: auto; margin-top: 10px; }
        .wifi-row { display: flex; align-items: center; justify-content: space-between; padding: 12px; border-bottom: 1px solid #eee; cursor: pointer; transition: background 0.2s; }
        .wifi-row:hover { background: #f5f5f5; }
        .wifi-name { font-weight: 600; }
        @keyframes pulse { 0% { opacity: 1; } 50% { opacity: 0.6; } 100% { opacity: 1; } }
        .loading { animation: pulse 1.5s infinite; }
    </style>
    <script>
        function getSignalIcon(rssi){ return rssi > -60 ? '📶' : (rssi > -80 ? '📡' : '⚠️'); }
        function getSignalColor(rssi){ return rssi > -60 ? '#00C853' : (rssi > -80 ? '#FFC107' : '#FF5722'); }

        function scanWiFi(){
            document.getElementById('wifi-container').innerHTML = '<div style="text-align:center;padding:20px" class="loading">Scanning networks...</div>';
            fetch('/scan').then(r=>r.json()).then(d=>{
                let c = document.getElementById('wifi-container');
                c.innerHTML = '';
                if(d.wifi.length==0){ c.innerHTML='<div style="padding:10px;text-align:center">No WiFi found</div>'; return; }
                d.wifi.forEach(w=>{
                    let div = document.createElement('div');
                    div.className = 'wifi-row';
                    div.innerHTML = `<div><span style="margin-right:10px">${getSignalIcon(w.rssi)}</span><span class="wifi-name">${w.ssid}</span></div><small style="color:${getSignalColor(w.rssi)}">${w.rssi}dBm</small>`;
                    div.onclick = function(){ selectWifi(w.ssid); };
                    c.appendChild(div);
                });
            }).catch(e=>alert('Scan failed'));
        }

        function selectWifi(ssid){
            document.getElementById('selected-ssid').value = ssid;
            document.getElementById('wifi-name-display').innerText = ssid;
            document.getElementById('password-card').style.display = 'block';
            document.getElementById('password-card').scrollIntoView({behavior: "smooth"});
        }

        function fetchD() {
            fetch('/data').then(r=>r.json()).then(d=>{
                if(document.activeElement.tagName !== "INPUT") {
                    document.getElementById('dev_id').value=d.id;
                    document.getElementById('cycle').value=d.cycle;
                    document.getElementById('auto').checked=d.auto;
                    
                    document.getElementById('s_min').value=d.s_min; document.getElementById('s_max').value=d.s_max;
                    document.getElementById('t_min').value=d.t_min; document.getElementById('t_max').value=d.t_max;
                    document.getElementById('h_min').value=d.h_min; document.getElementById('h_max').value=d.h_max;
                }
                document.getElementById('val_t').innerText = d.cur_t + "°C";
                document.getElementById('val_h').innerText = d.cur_h + "%";
                document.getElementById('val_s').innerText = d.cur_s + "%";
                
                let rStatus = document.getElementById('relay-box');
                let rText = document.getElementById('val_r');
                if(d.relay) { rStatus.classList.add('active'); rText.innerText = "RUNNING"; } 
                else { rStatus.classList.remove('active'); rText.innerText = "IDLE"; }
            });
        }

        function saveAll() {
            let btn = document.getElementById('btn-save');
            btn.innerText = "Saving...";
            btn.style.opacity = "0.7";
            
            let fd = new URLSearchParams();
            fd.append('dev_id', document.getElementById('dev_id').value);
            fd.append('cycle', document.getElementById('cycle').value);
            if(document.getElementById('auto').checked) fd.append('auto', 'on');
            
            fd.append('s_min', document.getElementById('s_min').value);
            fd.append('s_max', document.getElementById('s_max').value);
            fd.append('t_min', document.getElementById('t_min').value);
            fd.append('t_max', document.getElementById('t_max').value);
            fd.append('h_min', document.getElementById('h_min').value);
            fd.append('h_max', document.getElementById('h_max').value);
            
            // --- CHỈ LẤY WIFI TỪ SCAN ---
            let scanSSID = document.getElementById('selected-ssid').value;
            let scanPass = document.getElementById('selected-pass').value;
            
            if (scanSSID && scanSSID !== "") {
                fd.append('ssid', scanSSID);
                fd.append('pass', scanPass);
            }
            // ----------------------------

            fetch('/save-settings', {method:'POST', body:fd})
            .then(r=>r.json()).then(d=>{ 
                alert('✅ Settings Saved!'); 
                btn.innerText = "Save All Settings";
                btn.style.opacity = "1";
                if(scanSSID) location.reload(); 
            });
        }
        
        setInterval(fetchD, 2000);
        window.onload = fetchD;
    </script>
</head>
<body>
    <div class="container">
        <header>
            <h1>🌱 Smart Garden</h1>
            <p class="subtitle">ESP32 IoT Controller</p>
        </header>
        
        <div class="card">
            <div class="card-header">📊 Real-time Monitor</div>
            <div class="stat-grid">
                <div class="stat-item"><span class="stat-icon">🌡️</span><div class="stat-value" id="val_t">--</div><div class="stat-label">Temp</div></div>
                <div class="stat-item"><span class="stat-icon">💧</span><div class="stat-value" id="val_h">--</div><div class="stat-label">Humidity</div></div>
                <div class="stat-item"><span class="stat-icon">🌱</span><div class="stat-value" id="val_s">--</div><div class="stat-label">Soil</div></div>
                <div class="stat-item" id="relay-box"><span class="stat-icon">⚡</span><div class="stat-value" id="val_r">--</div><div class="stat-label">Pump</div></div>
            </div>
        </div>

        <form onsubmit="return false;">
            <div class="card">
                <div class="card-header">⚙️ System Config</div>
                <div class="toggle-wrapper">
                    <span style="font-weight:600; color:#333">🤖 Auto Mode</span>
                    <label class="switch"><input type="checkbox" id="auto"><span class="slider"></span></label>
                </div>
                <div style="height:15px"></div>
                <div class="row">
                    <div class="col"><label>Device ID</label><input type="text" id="dev_id"></div>
                    <div class="col"><label>Cycle (ms)</label><input type="number" id="cycle"></div>
                </div>
            </div>

            <div class="card">
                <div class="card-header">🎚️ Sensor Thresholds</div>
                <label>Soil Moisture Range (%)</label>
                <div class="row"><div class="col"><input type="number" id="s_min" placeholder="Min"></div><div class="col"><input type="number" id="s_max" placeholder="Max"></div></div>
                <label>Temperature Range (°C)</label>
                <div class="row"><div class="col"><input type="number" id="t_min" placeholder="Min"></div><div class="col"><input type="number" id="t_max" placeholder="Max"></div></div>
                <label>Humidity Range (%)</label>
                <div class="row"><div class="col"><input type="number" id="h_min" placeholder="Min"></div><div class="col"><input type="number" id="h_max" placeholder="Max"></div></div>
            </div>

            <div class="card">
                <div class="card-header">📡 Network Connection</div>
                <button class="secondary" onclick="scanWiFi()" style="margin-bottom:15px">🔍 Scan WiFi Networks</button>
                <div id="wifi-container"></div>
                
                <div id="password-card" style="display:none; margin-top:15px; background:#f0fcf4; padding:15px; border-radius:8px; border:1px solid #c8e6c9">
                    <label style="color:#009624">Connecting to: <b id="wifi-name-display"></b></label>
                    <input type="hidden" id="selected-ssid" name="ssid">
                    <input type="password" id="selected-pass" name="pass" placeholder="Enter WiFi Password">
                </div>
            </div>

            <button id="btn-save" onclick="saveAll()" style="margin-bottom: 30px">💾 Save All Settings</button>
        </form>
    </div>
</body>
</html>
)raw";

// --- XỬ LÝ TRANG CHỦ (ROOT) ---
void handleRoot() { 
    // Chúng ta không cần snprintf để điền dữ liệu ban đầu nữa vì JS sẽ tự fetch '/data' để điền
    // Điều này giúp giảm tải bộ nhớ RAM cho chuỗi HTML khổng lồ
    server.send(200, "text/html", index_html); 
}

// --- XỬ LÝ LƯU SETTINGS TỪ NÚT "SAVE" (AJAX) ---
void handleSaveSettings() {
    // Lưu các thông số cơ bản
    if(server.hasArg("dev_id")) sysConfig.device_id = server.arg("dev_id");
    if(server.hasArg("cycle")) sysConfig.data_cycle = server.arg("cycle").toInt();
    
    // Lưu Auto Mode
    sysConfig.auto_enable = server.hasArg("auto");

    // Lưu Thresholds
    if(server.hasArg("s_min")) sysConfig.soil_min = server.arg("s_min").toInt();
    if(server.hasArg("s_max")) sysConfig.soil_max = server.arg("s_max").toInt();
    
    // [MỚI] Lưu Temp/Humi Thresholds
    if(server.hasArg("t_min")) sysConfig.temp_min = server.arg("t_min").toInt();
    if(server.hasArg("t_max")) sysConfig.temp_max = server.arg("t_max").toInt();
    if(server.hasArg("h_min")) sysConfig.humi_min = server.arg("h_min").toInt();
    if(server.hasArg("h_max")) sysConfig.humi_max = server.arg("h_max").toInt();

    // Lưu WiFi nếu có
    if(server.hasArg("ssid") && server.arg("ssid").length() > 0) {
        sysConfig.wifi_ssid = server.arg("ssid");
        sysConfig.wifi_pass = server.arg("pass");
    }

    saveConfig();       // Lưu vào NVS
    firebasePushConfig(); // Đẩy ngay lên Firebase
    
    server.send(200, "application/json", "{\"status\":\"success\"}");
    
    // Nếu có đổi WiFi thì restart
    if(server.hasArg("ssid") && server.arg("ssid").length() > 0) {
        delay(1000);
        ESP.restart();
    }
}

// --- XỬ LÝ FORM CẤU HÌNH WIFI (POST /config) ---
void handleConfig() {
    if (server.hasArg("ssid") && server.hasArg("pass")) {
        sysConfig.wifi_ssid = server.arg("ssid");
        sysConfig.wifi_pass = server.arg("pass");
        
        // Lưu cả các thông số khác nếu user điền ở form chính
        if (server.hasArg("dev_id")) sysConfig.device_id = server.arg("dev_id");
        // ... (lưu các biến khác tương tự handleSaveSettings)

        saveConfig();
        
        // Gửi thông báo chuyển trang
        String s = "<h1>Saved! Connecting to " + sysConfig.wifi_ssid + "...</h1>";
        server.send(200, "text/html", s);
        
        // Đẩy config lên Firebase (nếu đang có mạng cũ, hoặc chờ kết nối mới)
        // Thường ở bước này ESP32 sắp reset WiFi nên có thể không push kịp
        // Nhưng khi kết nối thành công, sensor_task sẽ tự push lần đầu.
        
        delay(1000);
        ESP.restart();
    } else {
        server.send(400, "text/plain", "Missing SSID or Password");
    }
}

// --- API LẤY DATA CHO AJAX ---
void handleData() {
    JsonDocument doc;
    doc["id"] = sysConfig.device_id;
    doc["cycle"] = sysConfig.data_cycle;
    doc["ssid"] = sysConfig.wifi_ssid;
    doc["auto"] = sysConfig.auto_enable;
    
    doc["s_min"] = sysConfig.soil_min; doc["s_max"] = sysConfig.soil_max;
    // [MỚI] Gửi data ngưỡng mới về cho Web
    doc["t_min"] = sysConfig.temp_min; doc["t_max"] = sysConfig.temp_max;
    doc["h_min"] = sysConfig.humi_min; doc["h_max"] = sysConfig.humi_max;

    doc["cur_t"] = currentData.temp;
    doc["cur_h"] = currentData.hum;
    doc["cur_s"] = currentData.soil;
    doc["relay"] = currentData.relay_state ? 1 : 0;
    
    String json; serializeJson(doc, json);
    server.send(200, "application/json", json);
}

// --- API SCAN WIFI ---
void handleScan() {
    int n = WiFi.scanNetworks();
    JsonDocument doc;
    JsonArray arr = doc["wifi"].to<JsonArray>();
    for(int i=0; i<n; ++i) {
        JsonObject obj = arr.add<JsonObject>();
        obj["ssid"] = WiFi.SSID(i);
        obj["rssi"] = WiFi.RSSI(i);
    }
    String json; serializeJson(doc, json);
    server.send(200, "application/json", json);
}

// --- API TOGGLE RELAY ---
void handleToggle() {
    toggleRelay();
    needPushToFirebase = true;
    server.send(200, "text/plain", "OK");
}
// --- INIT NETWORK ---
void initNetwork() {
    server.on("/", handleRoot);
    server.on("/data", handleData);
    server.on("/save-settings", HTTP_POST, handleSaveSettings);
    server.on("/scan", handleScan);
    server.begin();
}

void handleNetworkLoop() {
    server.handleClient();
}

bool isApMode() { return _isApMode; }