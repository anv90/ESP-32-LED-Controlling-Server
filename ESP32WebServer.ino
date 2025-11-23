
#include <WiFi.h>
#include <WebServer.h>

/* SSID and pwd */
const char* ssid = "ESP32 Wifi AP";
const char* password = "123456789";

//initializing counter for visitors to web site
int counter = 0;

/*setting up IP*/
IPAddress local_ip(192,168,1,1);
IPAddress gateway(192,168,1,1);
IPAddress subnet(255,255,255,0);

//puuting server on default port
WebServer server(80);

String output32state = "off";

const int output32 = 32;

void setup() {
  Serial.begin(115200);

  // Initialize the output variables as outputs
  pinMode(output32, OUTPUT);

  digitalWrite(output32, LOW);

  //setting up access point with ssid, pwd, ip
  WiFi.softAP(ssid, password);
  WiFi.softAPConfig(local_ip, gateway, subnet);
  delay(100);
  
  //what to do when we get the home page
  server.on("/", handle_OnConnect);
  server.on("/controlled", handle_Controlled)
  server.onNotFound(handle_NotFound);
  
  //starting server
  server.begin();
  Serial.println("HTTP server started");
}

void loop() {
  server.handleClient();

}

void handle_OnConnect() {
  counter++;
  server.send(200, "text/html", createHTML());
}

//https://github.com/ilyarsln/ESP32-Access-Point/blob/main/apwebserver.ino
void handleControlled() {

  if (server.hasArg("led")) { //name on the fporm for html
    String ledValue = server.arg("led");
    if (ledValue == "1") {
      digitalWrite(GREEN_LED_PIN, HIGH);
      ledStateGreen = "ON"; //output32state
    } else {
      digitalWrite(GREEN_LED_PIN, LOW);
      ledStateGreen = "OFF";
    }
  } 

void handle_NotFound() {
  server.send(404, "text/plain", "Not found");
}

String createHTML() {
  String str = "<!DOCTYPE html> <html>";
  str += "<head><meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0, user-scalable=no\">";
  str += "<style>";
  str += "body {font-family: Arial, sans-serif; color: #444; text-align: center;}";
  str += ".title {font-size: 30px; font-weight: bold; letter-spacing: 2px; margin: 80px 0 55px;}";
  str += ".counter {font-size: 80px; font-weight: 300; line-height: 1; margin: 0px; color: #4285f4;}";
  str += "</style>";
  str += "</head>";
  str += "<body>";
  str += "<h1 class=\"title\">VISITOR COUNTER</h1>";
  str += "<div class=\"counter\">";
  str += counter;
  str += "</div>";
  str += "</body>";
  str += "</html>";
  return str;
}

