#include <WiFiS3.h>

// Motor Pins
#define ENA 10
#define IN1 9
#define IN2 11
#define ENB 5
#define IN3 7
#define IN4 6

const char* ssid = "Airtel_Akkibaba";  // PUT YOUR WIFI NAME HERE
const char* password = "Akki@2025";  // PUT YOUR WIFI PASSWORD HERE

WiFiServer server(80);

void setupMotorPins() {
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
}

void moveForward() {
  digitalWrite(IN1, HIGH); 
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH); 
  digitalWrite(IN4, LOW);
  analogWrite(ENA, 255); 
  analogWrite(ENB, 255);
  Serial.println("Moving Forward");
}

void moveBackward() {
  digitalWrite(IN1, LOW); 
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW); 
  digitalWrite(IN4, HIGH);
  analogWrite(ENA, 255); 
  analogWrite(ENB, 255);
  Serial.println("Moving Backward");
}

void turnLeft() {
  digitalWrite(IN1, LOW); 
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH); 
  digitalWrite(IN4, LOW);
  analogWrite(ENA, 255); 
  analogWrite(ENB, 255);
  Serial.println("Turning Left");
}

void turnRight() {
  digitalWrite(IN1, HIGH); 
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); 
  digitalWrite(IN4, HIGH);
  analogWrite(ENA, 255); 
  analogWrite(ENB, 255);
  Serial.println("Turning Right");
}

void stopMotors() {
  digitalWrite(IN1, LOW); 
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); 
  digitalWrite(IN4, LOW);
  analogWrite(ENA, 0); 
  analogWrite(ENB, 0);
  Serial.println("Motors Stopped");
}

void sendHTML(WiFiClient &client) {
  client.println("HTTP/1.1 200 OK");
  client.println("Content-Type: text/html");
  client.println("Connection: close");
  client.println();
  
  // Send HTML page in chunks
  client.print("<!DOCTYPE html><html><head>");
  client.print("<meta name='viewport' content='width=device-width, initial-scale=1.0'>");
  client.print("<title>WiFi Car Control</title>");
  client.print("<style>");
  client.print("*{margin:0;padding:0;box-sizing:border-box}");
  client.print("body{font-family:'Segoe UI',Tahoma,Geneva,Verdana,sans-serif;");
  client.print("background:linear-gradient(135deg,#667eea 0%,#764ba2 100%);");
  client.print("min-height:100vh;display:flex;justify-content:center;align-items:center;padding:20px}");
  client.print(".container{background:rgba(255,255,255,0.95);backdrop-filter:blur(10px);");
  client.print("border-radius:25px;padding:40px;box-shadow:0 20px 60px rgba(0,0,0,0.3);");
  client.print("max-width:500px;width:100%;animation:slideIn 0.5s ease-out}");
  client.print("@keyframes slideIn{from{opacity:0;transform:translateY(-30px)}");
  client.print("to{opacity:1;transform:translateY(0)}}");
  client.print("h1{text-align:center;color:#667eea;margin-bottom:10px;font-size:32px;");
  client.print("text-shadow:2px 2px 4px rgba(0,0,0,0.1)}");
  client.print(".subtitle{text-align:center;color:#666;margin-bottom:30px;font-size:14px}");
  client.print(".status-bar{background:linear-gradient(135deg,#667eea 0%,#764ba2 100%);");
  client.print("color:white;padding:15px;border-radius:15px;margin-bottom:30px;text-align:center;");
  client.print("box-shadow:0 4px 15px rgba(102,126,234,0.4)}");
  client.print(".status-bar p{margin:5px 0;font-size:16px;font-weight:500}");
  client.print(".keyboard-hint{background:linear-gradient(135deg,#f093fb 0%,#f5576c 100%);");
  client.print("color:white;padding:12px;border-radius:12px;margin-bottom:20px;");
  client.print("text-align:center;font-size:14px;box-shadow:0 4px 15px rgba(240,147,251,0.4)}");
  client.print(".controls{display:grid;grid-template-columns:repeat(3,1fr);gap:15px;margin-bottom:20px}");
  client.print("button{border:none;border-radius:15px;padding:20px;font-size:18px;");
  client.print("font-weight:bold;color:white;cursor:pointer;transition:all 0.3s ease;");
  client.print("box-shadow:0 4px 15px rgba(0,0,0,0.2);position:relative;overflow:hidden}");
  client.print("button:active,button.active{transform:scale(0.95);box-shadow:0 2px 10px rgba(0,0,0,0.3)}");
  client.print(".btn-forward{background:linear-gradient(135deg,#11998e 0%,#38ef7d 100%);grid-column:2}");
  client.print(".btn-left{background:linear-gradient(135deg,#f093fb 0%,#f5576c 100%);grid-column:1;grid-row:2}");
  client.print(".btn-stop{background:linear-gradient(135deg,#fa709a 0%,#fee140 100%);grid-column:2;grid-row:2;font-size:20px}");
  client.print(".btn-right{background:linear-gradient(135deg,#4facfe 0%,#00f2fe 100%);grid-column:3;grid-row:2}");
  client.print(".btn-backward{background:linear-gradient(135deg,#a8edea 0%,#fed6e3 100%);grid-column:2;grid-row:3}");
  client.print("button:hover{transform:translateY(-3px);box-shadow:0 8px 25px rgba(0,0,0,0.3)}");
  client.print(".icon{font-size:24px;display:block;margin-bottom:5px}");
  client.print(".footer{text-align:center;color:#999;font-size:12px;margin-top:20px}");
  client.print("@media (max-width:480px){.container{padding:25px}");
  client.print("h1{font-size:26px}button{padding:15px;font-size:16px}}");
  client.print("</style></head><body>");
  client.print("<div class='container'>");
  client.print("<h1>🚗 WiFi Car Control</h1>");
  client.print("<p class='subtitle'>Arduino UNO R4 WiFi</p>");
  client.print("<div class='status-bar'>");
  client.print("<p>🟢 Connected & Ready</p>");
  client.print("<p>Control your car remotely</p>");
  client.print("</div>");
  client.print("<div class='keyboard-hint'>");
  client.print("⌨️ Use WASD keys or touch buttons | Space to stop");
  client.print("</div>");
  client.print("<div class='controls'>");
  client.print("<button id='forward' class='btn-forward'>");
  client.print("<span class='icon'>⬆️</span>Forward</button>");
  client.print("<button id='left' class='btn-left'>");
  client.print("<span class='icon'>⬅️</span>Left</button>");
  client.print("<button id='stop' class='btn-stop'>");
  client.print("<span class='icon'>⏹️</span>STOP</button>");
  client.print("<button id='right' class='btn-right'>");
  client.print("<span class='icon'>➡️</span>Right</button>");
  client.print("<button id='backward' class='btn-backward'>");
  client.print("<span class='icon'>⬇️</span>Backward</button>");
  client.print("</div>");
  client.print("<div class='footer'>");
  client.print("<p id='lastCommand'>Last command: None</p>");
  client.print("</div></div>");
  
  // JavaScript code
  client.print("<script>");
  client.print("function sendCommand(cmd,name){");
  client.print("fetch('/'+cmd).then(r=>r.text()).then(()=>{");
  client.print("document.getElementById('lastCommand').textContent='Last command: '+name;");
  client.print("}).catch(e=>console.error(e));}");
  client.print("function highlightButton(id){");
  client.print("const btn=document.getElementById(id);");
  client.print("btn.classList.add('active');");
  client.print("setTimeout(()=>btn.classList.remove('active'),200);}");
  client.print("document.getElementById('forward').addEventListener('click',()=>{");
  client.print("sendCommand('f','Forward');highlightButton('forward');});");
  client.print("document.getElementById('backward').addEventListener('click',()=>{");
  client.print("sendCommand('b','Backward');highlightButton('backward');});");
  client.print("document.getElementById('left').addEventListener('click',()=>{");
  client.print("sendCommand('l','Left');highlightButton('left');});");
  client.print("document.getElementById('right').addEventListener('click',()=>{");
  client.print("sendCommand('r','Right');highlightButton('right');});");
  client.print("document.getElementById('stop').addEventListener('click',()=>{");
  client.print("sendCommand('s','Stop');highlightButton('stop');});");
  client.print("let activeKeys={};");
  client.print("document.addEventListener('keydown',(e)=>{");
  client.print("if(activeKeys[e.code])return;activeKeys[e.code]=true;");
  client.print("switch(e.code){");
  client.print("case 'KeyW':e.preventDefault();sendCommand('f','Forward (W)');highlightButton('forward');break;");
  client.print("case 'KeyS':e.preventDefault();sendCommand('b','Backward (S)');highlightButton('backward');break;");
  client.print("case 'KeyA':e.preventDefault();sendCommand('l','Left (A)');highlightButton('left');break;");
  client.print("case 'KeyD':e.preventDefault();sendCommand('r','Right (D)');highlightButton('right');break;");
  client.print("case 'Space':e.preventDefault();sendCommand('s','Stop (Space)');highlightButton('stop');break;");
  client.print("}});");
  client.print("document.addEventListener('keyup',(e)=>{activeKeys[e.code]=false;});");
  client.print("window.addEventListener('keydown',(e)=>{");
  client.print("if(['Space','ArrowUp','ArrowDown','ArrowLeft','ArrowRight'].includes(e.code)){e.preventDefault();}});");
  client.print("console.log('🎮 Keyboard controls active');");
  client.print("</script></body></html>");
}

void setup() {
  Serial.begin(115200);
  delay(2000);
  
  setupMotorPins();
  
  Serial.print("Connecting to WiFi");
  WiFi.begin(ssid, password);
  
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 20) {
    delay(500);
    Serial.print(".");
    attempts++;
  }
  
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println();
    delay(1000);
    Serial.println("WiFi connected!");
    Serial.print("IP: ");
    Serial.println(WiFi.localIP());
    server.begin();
    Serial.println("Server started");
  }
  
  stopMotors();
  Serial.println("=== WiFi Car Control Ready ===");
}

void loop() {
  WiFiClient client = server.available();
  
  if (client) {
    String req = client.readStringUntil('\r');
    client.flush();
    
    Serial.print("Request: ");
    Serial.println(req);
    
    // Process commands
    if (req.indexOf("GET /f") != -1) {
      moveForward();
    }
    else if (req.indexOf("GET /b") != -1) {
      moveBackward();
    }
    else if (req.indexOf("GET /l") != -1) {
      turnLeft();
    }
    else if (req.indexOf("GET /r") != -1) {
      turnRight();
    }
    else if (req.indexOf("GET /s") != -1) {
      stopMotors();
    }
    
    // Send the HTML page
    sendHTML(client);
    
    delay(10);
    client.stop();
  }
}
