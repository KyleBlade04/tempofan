#ifndef WEB_DASHBOARD_H
#define WEB_DASHBOARD_H

const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Tempo Fan Pro Control</title>
    <style>
        *{margin:0;padding:0;box-sizing:border-box}
        body{font-family:'Segoe UI',Tahoma,sans-serif;background:linear-gradient(135deg,#0f172a 0%,#1e293b 100%);color:#f8fafc;min-height:100vh;display:flex;justify-content:center;align-items:center;padding:20px}
        .dashboard{background:rgba(30,41,59,0.7);backdrop-filter:blur(12px);border:1px solid rgba(255,255,255,0.1);border-radius:32px;padding:30px;box-shadow:0 25px 50px -12px rgba(0,0,0,0.5);max-width:450px;width:100%;text-align:center}
        .header h1{font-size:20px;color:#38bdf8;letter-spacing:2px;text-transform:uppercase;margin-bottom:25px}
        
        /* Gauge & Thresholds */
        .gauge-section{display:flex;align-items:center;justify-content:center;gap:15px;margin-bottom:20px}
        .threshold-box{background:rgba(0,0,0,0.2);padding:10px;border-radius:15px;min-width:70px}
        .thresh-val{display:block;font-size:18px;font-weight:700;color:#94a3b8}
        .thresh-label{display:block;font-size:10px;text-transform:uppercase;color:#64748b}
        .on-box .thresh-val{color:#f87171}
        .off-box .thresh-val{color:#34d399}

        .gauge-container{position:relative;width:180px;height:180px}
        .gauge-bg{width:100%;height:100%}
        .temperature-display{position:absolute;top:50%;left:50%;transform:translate(-50%,-50%)}
        .temp-value{font-size:44px;font-weight:700;color:#fff}
        .temp-unit{font-size:16px;color:#94a3b8}

        /* Control Buttons */
        .controls-card{background:rgba(15,23,42,0.4);border-radius:24px;padding:20px}
        .mode-toggle{display:grid;grid-template-columns:1fr 1fr;gap:12px;margin-bottom:20px}
        
        button{background:rgba(255,255,255,0.05);border:1px solid rgba(255,255,255,0.05);color:#94a3b8;padding:14px;border-radius:16px;cursor:pointer;font-weight:600;font-size:14px;transition:all 0.1s ease}
        button:active{transform:scale(0.95)}
        
        /* Dynamic Button Colors */
        button.active{color:#fff;box-shadow:0 0 15px rgba(56,189,248,0.2);border-color:#38bdf8}
        #btnAuto.active{background:#38bdf8;border-color:#38bdf8}
        #btnManual.active{background:#818cf8;border-color:#818cf8}
        
        .speed-grid{display:grid;grid-template-columns:repeat(4,1fr);gap:10px;margin-bottom:20px}
        .speed-grid button:hover{background:rgba(255,255,255,0.1);color:#fff}
        .speed-grid button.manual-selected{background:#818cf8;color:#fff;border-color:#818cf8}
        #spd0.manual-selected{background:#f87171;border-color:#f87171}

        .btn-calibrate{width:100%;background:rgba(245,158,11,0.1);color:#f59e0b;border:1px solid rgba(245,158,11,0.2)}
        .btn-calibrate:hover{background:rgba(245,158,11,0.2)}
        .btn-calibrate.working{background:#f59e0b;color:#0f172a;animation:pulse 1s infinite}

        /* Fan Status */
        .fan-status{display:flex;align-items:center;justify-content:center;gap:12px;margin-top:25px;padding:15px;background:rgba(0,0,0,0.2);border-radius:18px}
        .fan-icon{width:40px;height:40px;color:#38bdf8}
        .spinning{animation:spin 2s linear infinite}
        @keyframes spin{from{transform:rotate(0deg)}to{transform:rotate(360deg)}}
        @keyframes pulse{0%,100%{opacity:1}50%{opacity:0.7}}

        .status-info{text-align:left}
        .status-info h2{font-size:16px;color:#fff;margin:0}
        .status-info p{font-size:12px;color:#94a3b8;margin:0}
    </style>
</head>
<body>
    <div class="dashboard">
        <div class="header"><h1>Tempo Fan Control</h1></div>
        
        <div class="gauge-section">
            <div class="threshold-box off-box">
                <span class="thresh-val" id="offVal">--</span>
                <span class="thresh-label">OFF AT</span>
            </div>
            
            <div class="gauge-container">
                <svg class="gauge-bg" viewBox="0 0 200 200">
                    <circle cx="100" cy="100" r="85" fill="none" stroke="#334155" stroke-width="12" stroke-dasharray="534" stroke-dashoffset="133.5" transform="rotate(135 100 100)" stroke-linecap="round"/>
                    <circle id="gaugeProgress" cx="100" cy="100" r="85" fill="none" stroke="#38bdf8" stroke-width="12" stroke-dasharray="534" stroke-dashoffset="534" transform="rotate(135 100 100)" stroke-linecap="round" style="transition:0.8s ease-out"/>
                </svg>
                <div class="temperature-display">
                    <span class="temp-value" id="tempValue">--</span><span class="temp-unit">°C</span>
                </div>
            </div>

            <div class="threshold-box on-box">
                <span class="thresh-val" id="onVal">--</span>
                <span class="thresh-label">ON AT</span>
            </div>
        </div>

        <div class="controls-card">
            <div class="mode-toggle">
                <button id="btnAuto" class="active" onclick="setMode('auto')">AUTO</button>
                <button id="btnManual" onclick="setMode('manual')">MANUAL</button>
            </div>
            
            <div class="speed-grid">
                <button id="spd0" onclick="setSpeed(0)">OFF</button>
                <button id="spd1" onclick="setSpeed(750)">LOW</button>
                <button id="spd2" onclick="setSpeed(900)">MED</button>
                <button id="spd3" onclick="setSpeed(1023)">HIGH</button>
            </div>
            
            <button class="btn-calibrate" id="btnCal" onclick="calibrate()">CALIBRATE ROOM</button>
        </div>

        <div class="fan-status">
            <svg id="fanIcon" class="fan-icon" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2">
                <circle cx="12" cy="12" r="2"/><path d="M12 2v4m0 12v4M2 12h4m12 0h4"/><path d="M4.93 4.93l2.83 2.83m8.48 8.48l2.83 2.83M4.93 19.07l2.83-2.83m8.48-8.48l2.83-2.83"/>
            </svg>
            <div class="status-info">
                <h2 id="fanText">Fan: Standby</h2>
                <p id="pwmInfo">Internal Speed: 0%</p>
            </div>
        </div>
    </div>

    <script>
        let currentMode = 'auto';
        let currentPwm = 0;
        let lastUserAction = 0; // Timestamp to prevent polling-flicker

        function updateUIState(mode, pwm) {
            // Update mode buttons
            document.getElementById('btnAuto').classList.toggle('active', mode === 'auto');
            document.getElementById('btnManual').classList.toggle('active', mode === 'manual');
            
            // Selection highlighting
            [0, 1, 2, 3].forEach(i => {
                const btn = document.getElementById('spd'+i);
                btn.classList.remove('manual-selected');
                if(mode === 'manual') {
                    if(pwm == 0 && i == 0) btn.classList.add('manual-selected');
                    else if(pwm > 0 && pwm <= 800 && i == 1) btn.classList.add('manual-selected');
                    else if(pwm > 800 && pwm <= 950 && i == 2) btn.classList.add('manual-selected');
                    else if(pwm > 950 && i == 3) btn.classList.add('manual-selected');
                }
            });
        }

        async function setMode(mode) {
            currentMode = mode;
            lastUserAction = Date.now();
            updateUIState(mode, currentPwm);
            fetch(`/control?mode=${mode}`);
        }

        async function setSpeed(pwm) {
            currentMode = 'manual';
            currentPwm = pwm;
            lastUserAction = Date.now();
            updateUIState('manual', pwm);
            fetch(`/control?mode=manual&pwm=${pwm}`);
        }

        async function calibrate() {
            const btn = document.getElementById('btnCal');
            btn.classList.add('working');
            btn.textContent = "CALIBRATING...";
            try {
                const response = await fetch('/calibrate');
                const data = await response.json();
                btn.textContent = "DONE!";
                setTimeout(() => {
                    btn.classList.remove('working');
                    btn.textContent = "CALIBRATE ROOM";
                }, 2000);
            } catch (e) { btn.textContent = "FAILED"; }
        }

        async function fetchData() {
            try {
                const response = await fetch('/data');
                const data = await response.json();
                
                // Update Sensors/Thresholds
                document.getElementById('tempValue').textContent = data.temp.toFixed(1);
                document.getElementById('onVal').textContent = data.on.toFixed(1) + '°';
                document.getElementById('offVal').textContent = data.off.toFixed(1) + '°';
                const percentage = Math.min(Math.max((data.temp - 20) / 25, 0), 1);
                document.getElementById('gaugeProgress').style.strokeDashoffset = 534 - (400 * percentage);

                // Update Fan Icon/Text
                const icon = document.getElementById('fanIcon');
                if (data.pwm > 0) {
                    icon.classList.add('spinning');
                    icon.style.animationDuration = (2200 - data.pwm*2) + 'ms';
                    document.getElementById('fanText').textContent = "Fan: ACTIVE";
                    document.getElementById('pwmInfo').textContent = Math.round(data.pwm/10.23) + "% Power Output";
                } else {
                    icon.classList.remove('spinning');
                    document.getElementById('fanText').textContent = "Fan: STANDBY";
                    document.getElementById('pwmInfo').textContent = "Fan is currently off";
                }

                // SYNC UI: Only overwrite if the user hasn't clicked anything in the last 1.5 seconds
                if (Date.now() - lastUserAction > 1500) {
                    currentMode = data.mode;
                    currentPwm = data.pwm;
                    updateUIState(data.mode, data.pwm);
                }
            } catch (e) {}
        }
        setInterval(fetchData, 1000);
    </script>
</body>
</html>
)rawliteral";

#endif
