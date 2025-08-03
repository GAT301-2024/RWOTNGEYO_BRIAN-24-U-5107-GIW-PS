#include <WiFi.h>

// Our network credentials
const char* ssid = "Brayanz";
const char* password = "Brayanz91.";

// Set GPIOs for lights
const int light1 = 16;
const int light2 = 17;
const int light3 = 18;

// WiFi server on port 80
WiFiServer server(80);

void setup() {
  Serial.begin(115200);

  // Set pins as outputs
  pinMode(light1, OUTPUT);
  pinMode(light2, OUTPUT);
  pinMode(light3, OUTPUT);

  // Start with lights off
  digitalWrite(light1, LOW);
  digitalWrite(light2, LOW);
  digitalWrite(light3, LOW);

  // Connect to Wi-Fi
  WiFi.begin(ssid, password);
  Serial.print("Connecting to Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.print("Connected! IP Address: ");
  Serial.println(WiFi.localIP());

  // Start server
  server.begin();
}

void loop() {
  WiFiClient client = server.available();
  if (client) {
    Serial.println("Client connected.");
    String request = client.readStringUntil('\r');
    Serial.println("Request: " + request);
    client.flush();

    // Simple URL parsing
    if (request.indexOf("/light1/on") != -1) {
      digitalWrite(light1, HIGH);
    } else if (request.indexOf("/light1/off") != -1) {
      digitalWrite(light1, LOW);
    }

    if (request.indexOf("/light2/on") != -1) {
      digitalWrite(light2, HIGH);
    } else if (request.indexOf("/light2/off") != -1) {
      digitalWrite(light2, LOW);
    }

    if (request.indexOf("/light3/on") != -1) {
      digitalWrite(light3, HIGH);
    } else if (request.indexOf("/light3/off") != -1) {
      digitalWrite(light3, LOW);
    }

   client.println("HTTP/1.1 200 OK");
client.println("Content-Type: text/html");
client.println();
client.println("<html>");
client.println("<head>");
client.println("<title>ESP32 Home Lighting</title>");
client.println("<style>");
client.println("body { font-family: Arial, sans-serif; background-color: #f8f9fa; padding: 20px; text-align: center; }");
client.println("h2 { color: #333; margin-bottom: 30px; }");
client.println(".card { background: white; border-radius: 10px; box-shadow: 0 2px 10px rgba(0,0,0,0.1); padding: 20px; margin: 20px auto; width: 300px; }");
client.println(".status { margin-bottom: 10px; font-weight: bold; color: #555; }");
client.println(".btn { display: inline-block; margin: 10px 5px; padding: 10px 20px; text-decoration: none; color: white; border-radius: 5px; font-size: 16px; }");
client.println(".on { background-color: #28a745; }");
client.println(".off { background-color: #dc3545; }");
client.println(".btn:hover { opacity: 0.85; }");
client.println("</style>");
client.println("</head>");
client.println("<body>");
client.println("<h2>ESP32 Wi-Fi Lighting Control</h2>");

client.println("<div class=\"card\">");
client.println("<div class=\"status\">Light 1: <span id=\"status1\">OFF</span></div>");
client.println("<a class=\"btn on\" href=\"/light1/on\">Turn ON</a>");
client.println("<a class=\"btn off\" href=\"/light1/off\">Turn OFF</a>");
client.println("</div>");

client.println("<div class=\"card\">");
client.println("<div class=\"status\">Light 2: <span id=\"status2\">OFF</span></div>");
client.println("<a class=\"btn on\" href=\"/light2/on\">Turn ON</a>");
client.println("<a class=\"btn off\" href=\"/light2/off\">Turn OFF</a>");
client.println("</div>");

client.println("<div class=\"card\">");
client.println("<div class=\"status\">Light 3: <span id=\"status3\">OFF</span></div>");
client.println("<a class=\"btn on\" href=\"/light3/on\">Turn ON</a>");
client.println("<a class=\"btn off\" href=\"/light3/off\">Turn OFF</a>");
client.println("</div>");

client.println("</body>");
client.println("</html>");

    
    delay(1);
    Serial.println("Client disconnected.");
  }
}
