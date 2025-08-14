#include <WiFi.h>
#include <WebServer.h>
#include <TM1637Display.h>  // 4 Segment display library

// 4 Segment displays definitions
#define CLK 26
#define DIO 27
TM1637Display display(CLK, DIO);

// network credentials
const char* ssid = "Elijah's S25 Ultra";
const char* password = "largeocean922";

WebServer server(80);


int currentRandomNum;


void setup() {
  // put your setup code here, to run once:
  display.setBrightness(7);  // Highest brightness level
  Serial.begin(115200);

  // // Setup connected to existing wifi network
  // Serial.println("Connecting to ");
  // Serial.println(ssid);
  // WiFi.begin(ssid, password);
  // while (WiFi.status() != WL_CONNECTED) {
  //   delay(500);
  //   Serial.print(".");
  // }
  // Serial.println("");
  // Serial.println("WiFi connected.");
  // Serial.println("IP address: ");
  // Serial.println(WiFi.localIP());

  // Set ESP32 as acces point
  Serial.print("Setting as acces point ");
  WiFi.mode(WIFI_AP);
  WiFi.softAP(ssid, password)

  Serial.println("");
  Serial.prtinln("ESP32 Wi-Fi Access Point ready!");
  IPAddress IP = WiFi.softAPIP();
  Serial.print("AP IP Address: ");
  Serial.prtinln(IP)
  
  // Server route setup
  server.on("/", handleRoot);

  // Start server
  server.begin();
  Serial.println("HTTP server started");
}


void loop() {
  server.handleClient();
}


void handleRoot(){
  String html = "<!DOCTYPE html><html><head><meta name=\'viewport\' content=\'width=device-width, initial-scale=1\'><link rel=\'icon\' href=\'data:,\'>";
  html += "<style>html { font-family: Helvetica; display: inline-block; margin: 0px auto; text-align: center; } .button { background-color: #4CAF50; border: none; color: white; padding: 16px 40px; text-decoration: none; font-size: 30px; margin: 2px; cursor: pointer; } .button2 { background-color: #555555; } </style> </head> <body> <h1>ESP32 Web Server</h1> </body></html>";

  server.send(200, "text/html", html);
}


void generateRandomDisplay() {
  int maxDisplayNum = 10000;  // exclusive of last digit i.e 9999
  currentRandomNum = random(maxDisplayNum);
  display.showNumberDec(currentRandomNum);
}