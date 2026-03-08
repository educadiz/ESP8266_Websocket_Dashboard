#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <WebSocketsServer.h>

const char* ssid = "NOTEBOOK_EC";
const char* password = "22602260";

// Dados de conexão:
IPAddress local_IP(192,168,4,50);
IPAddress gateway(192,168,4,1);
IPAddress subnet(255,255,255,0);

ESP8266WebServer server(80);
WebSocketsServer webSocket = WebSocketsServer(81);

#define MOTOR_PIN D0
#define WIFI_LED D4

bool motorState = false;

unsigned long wifiLedTimer = 0;
bool wifiLedState = false;


// Aqui começa o HTML do Dashboard:
const char webpage[] PROGMEM = R"=====(

<!DOCTYPE html>
<html>

<head>
<meta charset="UTF-8">
<title>ESP8266 Motor Control</title>

<style>

body{
font-family:Arial;
background:#111;
color:white;
text-align:center;
margin-top:40px;
}

.panel{
background:#1c1c1c;
width:420px;
margin:auto;
padding:25px;
border-radius:12px;
box-shadow:0 0 10px rgba(0,0,0,0.6);
}

button{
width:150px;
height:55px;
font-size:18px;
margin:10px;
border:none;
border-radius:10px;
cursor:pointer;
}

.on{background:#2ecc71;}
.off{background:#e74c3c;}

.status{
margin-top:15px;
font-size:18px;
}

.gear{
font-size:60px;
margin:20px;
display:inline-block;
}

.spin{
animation:spin 1s linear infinite;
}

@keyframes spin{
from{transform:rotate(0deg);}
to{transform:rotate(360deg);}
}

</style>
</head>

<body>

<div class="panel">

<h2>Controle de Motor</h2>

<div id="gear" class="gear">⚙</div>

<div class="status">
Motor: <span id="motor">DESLIGADO</span>
</div>

<div class="status">
Tempo conectado: <span id="time">0</span> s
</div>

<button class="on" onclick="ligar()">LIGAR</button>
<button class="off" onclick="desligar()">DESLIGAR</button>

</div>

<script>

let ws;
let startTime;

function init(){

ws = new WebSocket("ws://" + location.hostname + ":81/");

ws.onopen = function(){
startTime = Date.now();
};

ws.onmessage = function(event){

if(event.data == "ON"){
document.getElementById("motor").innerHTML="LIGADO";
document.getElementById("gear").classList.add("spin");
}

if(event.data == "OFF"){
document.getElementById("motor").innerHTML="DESLIGADO";
document.getElementById("gear").classList.remove("spin");
}

}

}

function ligar(){
ws.send("ON");
}

function desligar(){
ws.send("OFF");
}

setInterval(function(){

if(startTime){
let sec = Math.floor((Date.now() - startTime)/1000);
document.getElementById("time").innerHTML = sec;
}

},1000);

window.onload = init;

</script>

</body>

</html>

)=====";


void handleRoot(){
 server.send_P(200,"text/html",webpage);
}

void webSocketEvent(uint8_t num, WStype_t type, uint8_t * payload, size_t length){

 if(type == WStype_TEXT){

  String msg = String((char*)payload);

  if(msg == "ON"){
   motorState = true;
   digitalWrite(MOTOR_PIN,HIGH);
   webSocket.broadcastTXT("ON");
  }

  if(msg == "OFF"){
   motorState = false;
   digitalWrite(MOTOR_PIN,LOW);
   webSocket.broadcastTXT("OFF");
  }

 }

}

void setup(){

Serial.begin(115200);

pinMode(MOTOR_PIN,OUTPUT);
pinMode(WIFI_LED,OUTPUT);

WiFi.config(local_IP,gateway,subnet);
WiFi.begin(ssid,password);

Serial.print("Conectando: Aguarde!");

while(WiFi.status()!=WL_CONNECTED){
 delay(500);
 Serial.print(">");
}

Serial.println("");
Serial.println("WiFi conectado:");
Serial.print("SSID: ");
Serial.println(WiFi.SSID());
Serial.print("IP Local: ");
Serial.println(WiFi.localIP());

server.on("/",handleRoot);
server.begin();

webSocket.begin();
webSocket.onEvent(webSocketEvent);

}

void loop(){

webSocket.loop();
server.handleClient();

if(WiFi.status()==WL_CONNECTED){

 if(millis() - wifiLedTimer > 500){

  wifiLedTimer = millis();

  wifiLedState = !wifiLedState;

  digitalWrite(WIFI_LED,wifiLedState);

 }

}

}