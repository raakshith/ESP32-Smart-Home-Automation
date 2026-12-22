#include <WiFi.h>
#include <WebServer.h>

// ---------------- Wi-Fi Access Point ----------------
const char* ssid = "SmartHome_ESP32";
const char* password = "12345678"; // Change before public deployment.

// ---------------- ESP32 Pin Configuration ----------------
#define PIR_SENSOR   27
#define IR_SENSOR    34  // Use ADC1 pin so analogRead works while Wi-Fi is active.
#define RELAY_PIN    26
#define LED_PIN      18
#define BUZZER_PIN   25

// ---------------- Sensor / Output Configuration ----------------
#define IR_THRESHOLD 2300

// Your reported dashboard behavior was inverted, so this is set to LOW.
// If the IR status becomes reversed after calibration, change LOW to HIGH.
#define IR_DETECT_POLARITY LOW

// Most relay modules are active LOW. Swap these if your relay behaves oppositely.
#define RELAY_ON  LOW
#define RELAY_OFF HIGH

WebServer server(80);

bool motionDetected = false;
bool obstacleDetected = false;
int irValue = 0;

bool automaticMode = true;
bool manualRelay = false;
bool manualLED = false;
bool manualBuzzer = false;

bool relayState = false;
bool ledState = false;
bool buzzerState = false;

int readIRSensor() {
  long total = 0;
  for (int i = 0; i < 8; i++) {
    total += analogRead(IR_SENSOR);
    delayMicroseconds(500);
  }
  return total / 8;
}

void applyOutputs() {
  if (automaticMode) {
    bool alert = motionDetected || obstacleDetected;
    relayState = alert;
    ledState = alert;
    buzzerState = alert;
  } else {
    relayState = manualRelay;
    ledState = manualLED;
    buzzerState = manualBuzzer;
  }

  digitalWrite(RELAY_PIN, relayState ? RELAY_ON : RELAY_OFF);
  digitalWrite(LED_PIN, ledState ? HIGH : LOW);
  digitalWrite(BUZZER_PIN, buzzerState ? HIGH : LOW);
}

void updateSensors() {
  motionDetected = (digitalRead(PIR_SENSOR) == HIGH);
  irValue = readIRSensor();

#if IR_DETECT_POLARITY == HIGH
  obstacleDetected = (irValue > IR_THRESHOLD);
#else
  obstacleDetected = (irValue < IR_THRESHOLD);
#endif

  applyOutputs();
}

void handleRoot() {
  const char page[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Smart Home Automation</title>
<style>
body{font-family:Arial,sans-serif;background:#101827;color:#fff;text-align:center;margin:0;padding:15px}
h1{color:#00d4ff}.card{background:#1e293b;padding:18px;margin:12px auto;border-radius:12px;max-width:420px}
.status{font-size:20px;font-weight:bold}button{padding:12px 18px;margin:5px;border:0;border-radius:8px;font-size:15px;cursor:pointer}
.on{background:#16a34a;color:#fff}.off{background:#dc2626;color:#fff}.mode{background:#0284c7;color:#fff}
</style>
</head>
<body>
<h1>SMART HOME SYSTEM</h1><p>ESP32 Automation Dashboard</p>
<div class="card"><h2>Operating Mode</h2><p id="mode" class="status">AUTO</p>
<button class="mode" onclick="setMode('auto')">AUTO MODE</button>
<button class="mode" onclick="setMode('manual')">MANUAL MODE</button></div>
<div class="card"><h2>Sensor Monitoring</h2>
<p>PIR Motion: <span id="pir">Loading</span></p>
<p>IR Sensor: <span id="ir">Loading</span></p>
<p>IR Analog Value: <span id="irValue">0</span></p></div>
<div class="card"><h2>Output Status</h2>
<p>Relay: <span id="relay">OFF</span></p>
<p>LED: <span id="led">OFF</span></p>
<p>Buzzer: <span id="buzzer">OFF</span></p></div>
<div class="card"><h2>Manual Controls</h2>
<h3>Relay</h3><button class="on" onclick="control('relay','on')">ON</button><button class="off" onclick="control('relay','off')">OFF</button>
<h3>LED</h3><button class="on" onclick="control('led','on')">ON</button><button class="off" onclick="control('led','off')">OFF</button>
<h3>Buzzer</h3><button class="on" onclick="control('buzzer','on')">ON</button><button class="off" onclick="control('buzzer','off')">OFF</button>
</div>
<script>
function setMode(mode){fetch('/mode?set='+mode);}
function control(device,state){fetch('/control?device='+device+'&state='+state);}
function updateDashboard(){
 fetch('/status').then(r=>r.json()).then(d=>{
  document.getElementById('mode').innerText=d.mode;
  document.getElementById('pir').innerText=d.motion?'MOTION DETECTED':'NO MOTION';
  document.getElementById('ir').innerText=d.obstacle?'OBSTACLE DETECTED':'AREA CLEAR';
  document.getElementById('irValue').innerText=d.irValue;
  document.getElementById('relay').innerText=d.relay?'ON':'OFF';
  document.getElementById('led').innerText=d.led?'ON':'OFF';
  document.getElementById('buzzer').innerText=d.buzzer?'ON':'OFF';
 }).catch(e=>console.log(e));
}
setInterval(updateDashboard,500);updateDashboard();
</script>
</body></html>
)rawliteral";
  server.send(200, "text/html", page);
}

void handleStatus() {
  updateSensors();
  String json = "{";
  json += "\"mode\":\"";
  json += (automaticMode ? "AUTO" : "MANUAL");
  json += "\",";
  json += "\"motion\":";
  json += (motionDetected ? "true" : "false");
  json += ",";
  json += "\"obstacle\":";
  json += (obstacleDetected ? "true" : "false");
  json += ",";
  json += "\"irValue\":";
  json += String(irValue);
  json += ",";
  json += "\"relay\":";
  json += (relayState ? "true" : "false");
  json += ",";
  json += "\"led\":";
  json += (ledState ? "true" : "false");
  json += ",";
  json += "\"buzzer\":";
  json += (buzzerState ? "true" : "false");
  json += "}";
  server.send(200, "application/json", json);
}

void handleMode() {
  String mode = server.arg("set");
  if (mode == "auto") automaticMode = true;
  else if (mode == "manual") automaticMode = false;
  applyOutputs();
  server.send(200, "text/plain", "Mode Updated");
}

void handleControl() {
  if (automaticMode) {
    server.send(403, "text/plain", "Switch to MANUAL mode first");
    return;
  }

  String device = server.arg("device");
  bool value = (server.arg("state") == "on");

  if (device == "relay") manualRelay = value;
  else if (device == "led") manualLED = value;
  else if (device == "buzzer") manualBuzzer = value;

  applyOutputs();
  server.send(200, "text/plain", "Control Updated");
}

void setup() {
  Serial.begin(115200);

  pinMode(PIR_SENSOR, INPUT);
  pinMode(IR_SENSOR, INPUT);
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  analogReadResolution(12);
  digitalWrite(RELAY_PIN, RELAY_OFF);
  digitalWrite(LED_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);

  Serial.println();
  Serial.println("SMART HOME AUTOMATION SYSTEM");

  WiFi.mode(WIFI_AP);
  WiFi.softAP(ssid, password);

  Serial.println("WiFi Started");
  Serial.print("WiFi Name: ");
  Serial.println(ssid);
  Serial.print("Dashboard IP: ");
  Serial.println(WiFi.softAPIP());

  server.on("/", handleRoot);
  server.on("/status", handleStatus);
  server.on("/mode", handleMode);
  server.on("/control", handleControl);
  server.begin();

  Serial.println("Website Server Started");
}

void loop() {
  server.handleClient();
  updateSensors();
  delay(20);
}
