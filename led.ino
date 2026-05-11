

#include <ESP8266WiFi.h>

// WiFi credentials
const char* ssid = "realme 9i";
const char* password = "12344321";

// Create server on port 80
WiFiServer server(80);

void setup() {

  // Set D1 pin as output
  pinMode(D1, OUTPUT);

  // Initially turn LED OFF
  digitalWrite(D1, LOW);

  // Start serial communication
  Serial.begin(9600);

  Serial.print("Connecting to ");
  Serial.println(ssid);

  // Set WiFi mode
  WiFi.mode(WIFI_STA);

  // Connect to WiFi
  WiFi.begin(ssid, password);

  // Wait until connected
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("NodeMCU is connected to WiFi");

  // Print IP address
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  // Start server
  server.begin();

  delay(3000);
}

void loop() {

  // Check for client connection
  WiFiClient client = server.available();

  // If client connected
  if (client) {

    // Read request from browser
    String request = client.readStringUntil('\r');

    // Clear remaining data
    client.flush();

    // Print request on serial monitor
    Serial.println(request);

    // LED ON condition
    if (request.indexOf("/ledon") != -1) {

      digitalWrite(D1, HIGH);

      Serial.println("LED is ON");
    }

    // LED OFF condition
    if (request.indexOf("/ledoff") != -1) {

      digitalWrite(D1, LOW);

      Serial.println("LED is OFF");
    }

    // Send HTML response to browser
    client.println("HTTP/1.1 200 OK");
    client.println("Content-Type: text/html");
    client.println("");

    client.println("<!DOCTYPE HTML>");
    client.println("<html>");

    client.println("<head>");
    client.println("<title>Controlling LED</title>");
    client.println("</head>");

    client.println("<body align='center'>");

    client.println("<h1>NodeMCU and WiFi Network</h1>");

    // ON Button
    client.println("<p><a href=\"/ledon\">");
    client.println("<button style='height:60px; width:200px; background-color:yellow;'>ON</button>");
    client.println("</a></p>");

    // OFF Button
    client.println("<p><a href=\"/ledoff\">");
    client.println("<button style='height:60px; width:200px; background-color:yellow;'>OFF</button>");
    client.println("</a></p>");

    client.println("</body>");
    client.println("</html>");

    // Disconnect client
    client.stop();

    Serial.println("Client disconnected");
    Serial.println("----------------------");
  }
}
