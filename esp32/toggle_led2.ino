#include <WiFi.h>
#define LED 2

const char* ssid = "yourwifiname";
const char* password = "yourpassword";

WiFiServer server(80);

String header;

String led_state = "off";

unsigned long current_time = millis();
unsigned long previous_time = 0;
const long timeout_time = 2000;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);

  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);

  Serial.print("Connecting to : ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);
  while(WiFi.status() != WL_CONNECTED){
    delay(500);
    Serial.println(".");
  }

  Serial.println("\nWiFi connected.");
  Serial.print("IP address : ");
  Serial.println(WiFi.localIP());

  server.begin();
}

void loop() {
  // put your main code here, to run repeatedly:
  WiFiClient client = server.available();

  if(client){
    current_time = millis();
    previous_time = current_time;
    Serial.println("New Client.");
    String current_line = "";

    while(client.connected() && current_time - previous_time <= timeout_time){
      current_time = millis();

      if(client.available()){
        char c = client.read();
        Serial.write(c);
        header += c;
        if(c == '\n'){
          if(current_line.length() == 0){
            client.println("HTTP/1.1 200 OK");
            client.println("Content-Type: text/html");
            client.println("Connection: close");
            client.println();

            if(header.indexOf("GET /on") >= 0){
              Serial.println("LED ON");
              led_state = "on";
              digitalWrite(LED, HIGH);
            } else if(header.indexOf("GET /off") >= 0){
              Serial.println("LED OFF");
              led_state = "off";
              digitalWrite(LED, LOW);
            }

            client.println("<!DOCTYPE html><html>");
            client.println("<head><meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">");
            client.println("<link rel=\"icon\" href=\"data:,\">");

            client.println("<style>html { font-family: Helvetica; display: inline-block; margin: 0px auto; text-align: center;}");
            client.println(".button { background-color: #4CAF50; border: none; color: white; padding: 16px 40px;");
            client.println("text-decoration: none; font-size: 30px; margin: 2px; cursor: pointer;}");
            client.println(".button2 {background-color: #555555;}</style></head>");

            client.println("<body><h1>ESP Web Server</h1>");

            client.println("<p>LED state - "+led_state+"</p>");

            if(led_state == "off"){
              client.println("<p><a href=\"/on\"><button class=\"button\">ON</button></a></p>");
            } else {
              client.println("<p><a href=\"/off\"><button class=\"button button2\">OFF</button></a></p>");
            }

            client.println("</body></html>");
            client.println("");
            break;
          } else {
            current_line = "";
          }
        } else if (c != '\r'){
          current_line += c;
        }
      }
    }
    header = "";

    client.stop();
    Serial.println("Client disconnected");
    Serial.println();
  }
}
