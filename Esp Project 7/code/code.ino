#include <WiFi.h>
#include <WebServer.h>
#include <DHT.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

/* WIFI */
const char* ssid = "Ptcl Home";
const char* password = "894c33e66";

/* SERVER */
WebServer server(80);

/* DHT11 */
#define DHTPIN 4
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

/* SENSORS */
#define SOIL_PIN 34
#define GAS_PIN 35

/* OLED */
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

/* VARIABLES */
float temperature = 0;
float humidity = 0;
int moisture = 0;
int gasValue = 0;

/* DASHBOARD PAGE */
String webpage = R"====(
<!DOCTYPE html>
<html>
<head>
<title>Smart Agriculture</title>

<style>

body{
font-family: Arial;
background:#eef5f3;
text-align:center;
}

h1{
color:#2e7d32;
}

.container{
display:grid;
grid-template-columns:repeat(auto-fit,minmax(200px,1fr));
gap:20px;
padding:20px;
}

.card{
background:white;
padding:25px;
border-radius:12px;
box-shadow:0px 4px 12px rgba(0,0,0,0.1);
}

.value{
font-size:32px;
font-weight:bold;
margin-top:10px;
}

.temp{color:#e53935;}
.hum{color:#1e88e5;}
.soil{color:#43a047;}
.gas{color:#fb8c00;}

</style>

</head>

<body>

<h1> Smart Agriculture Monitoring</h1>

<div class="container">

<div class="card">
Temperature
<div id="temp" class="value temp">--</div>
</div>

<div class="card">
Humidity
<div id="hum" class="value hum">--</div>
</div>

<div class="card">
Soil Moisture
<div id="soil" class="value soil">--</div>
</div>

<div class="card">
Gas Level
<div id="gas" class="value gas">--</div>
</div>

</div>

<script>

function updateData(){

fetch("/data")
.then(response => response.json())
.then(data => {

document.getElementById("temp").innerHTML = data.temp + " °C";
document.getElementById("hum").innerHTML = data.hum + " %";
document.getElementById("soil").innerHTML = data.soil + " %";
document.getElementById("gas").innerHTML = data.gas;

});

}

setInterval(updateData,2000);
updateData();

</script>

</body>
</html>
)====";

/* WEB HANDLERS */

void handleRoot(){
server.send(200,"text/html",webpage);
}

void handleData(){

String json = "{";
json += "\"temp\":" + String(temperature) + ",";
json += "\"hum\":" + String(humidity) + ",";
json += "\"soil\":" + String(moisture) + ",";
json += "\"gas\":" + String(gasValue);
json += "}";

server.send(200,"application/json",json);
}

void setup(){

Serial.begin(115200);

Wire.begin(21,22);

/* OLED */
if(!display.begin(SSD1306_SWITCHCAPVCC,0x3C)){
Serial.println("OLED Failed");
while(true);
}

display.clearDisplay();
display.setTextColor(WHITE);
display.setTextSize(2);
display.setCursor(0,10);
display.println("ESP32 OK");
display.display();

delay(2000);

display.setTextSize(2);

/* SENSORS */
dht.begin();
pinMode(SOIL_PIN,INPUT);
pinMode(GAS_PIN,INPUT);

/* WIFI */
WiFi.begin(ssid,password);

while(WiFi.status()!=WL_CONNECTED){
delay(500);
Serial.print(".");
}

Serial.println("");
Serial.print("IP Address: ");
Serial.println(WiFi.localIP());

/* WEB SERVER */
server.on("/",handleRoot);
server.on("/data",handleData);

server.begin();

}

void loop(){

server.handleClient();

/* READ DHT */
float t = dht.readTemperature();
float h = dht.readHumidity();

if(!isnan(t)) temperature = t;
if(!isnan(h)) humidity = h;

/* SOIL */
int raw = analogRead(SOIL_PIN);
moisture = map(raw,0,4095,100,0);

/* GAS */
gasValue = analogRead(GAS_PIN);

/* OLED DISPLAY */

display.clearDisplay();


display.setCursor(0,0);
display.print("Temp:");
display.print(temperature);
display.println("C");

display.setCursor(0,15);
display.print("Hum:");
display.print(humidity);
display.println("%");

display.setCursor(0,30);
display.print("Soil:");
display.print(moisture);
display.println("%");

display.setCursor(0,45);
display.print("Gas:");
display.print(gasValue);

display.display();

delay(2000);

}
