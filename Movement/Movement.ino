#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <WiFiClient.h>

// ===== WiFi Credentials =====
const char* ssid = "H-417";
const char* password = "air@1308";

// ===== Email API =====
const char* emailApiUrl = "http://192.168.1.7:3000/api/send-email";
const char* emergencyEmail = "your_email@gmail.com"; // Receiver email

// ===== Motor Pins =====
#define IN1 D1
#define IN2 D2
#define IN3 D3
#define IN4 D4

// ===== SOS Button =====
#define SOS_BUTTON D0
bool sosPressed = false;

// ===== Server =====
WiFiServer server(80);
WiFiClient httpClient;
HTTPClient http;

// ================= SETUP =================
void setup() {
  Serial.begin(9600);
  WiFi.begin(ssid, password);
  Serial.println("Connecting to WiFi...");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nConnected!");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(SOS_BUTTON, INPUT_PULLUP);

  stopMotors();
  server.begin();
  Serial.println("HTTP server started");
}

// ================= LOOP =================
void loop() {
  // --- Check SOS Button ---
  if (digitalRead(SOS_BUTTON) == LOW && !sosPressed) {
    sosPressed = true;
    Serial.println(" SOS Button Pressed!");
    sendEmergencyEmail();
  } else if (digitalRead(SOS_BUTTON) == HIGH) {
    sosPressed = false;
  }

  WiFiClient client = server.available();
  if (!client) return;

  Serial.println("\nNew Client Connected.");
  String request = client.readStringUntil('\r');
  Serial.println(request);
  client.flush();

  // --- Build base headers ---
  String headers =
    "HTTP/1.1 200 OK\r\n"
    "Access-Control-Allow-Origin: *\r\n"
    "Content-Type: text/plain\r\n"
    "Connection: close\r\n"
    "Content-Length: ";

  String response = "";

  // --- Handle Routes ---
  if (request.indexOf("/forward") != -1) {
    forward();
    response = "Moving Forward";
  } 
  else if (request.indexOf("/backward") != -1 || request.indexOf("/back") != -1) {
    backward();
    response = "Moving Backward";
  } 
  else if (request.indexOf("/left") != -1) {
    left();
    response = "Turning Left";
  } 
  else if (request.indexOf("/right") != -1) {
    right();
    response = "Turning Right";
  } 
  else if (request.indexOf("/stop") != -1) {
    stopMotors();
    response = "Stopped";
  } 
  else if (request.indexOf("/sos") != -1) {
    sendEmergencyEmail();
    response = "SOS Email Sent!";
  } 
  else if (request.indexOf("GET /") != -1 || request.indexOf("GET / HTTP") != -1) {
    response = "Wheelchair Controller Online";
  } 
  else {
    response = "Unknown Command";
  }

  // --- Send response ---
  client.print(headers + String(response.length()) + "\r\n\r\n" + response);

  delay(10);
  client.stop();
  Serial.println("Client disconnected.");
}

// ================= MOTOR FUNCTIONS =================
void forward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void backward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void left() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void right() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void stopMotors() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

// ================= EMAIL FUNCTION =================
void sendEmergencyEmail() {
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("WiFi connected. Sending SOS email...");

    http.begin(httpClient, emailApiUrl);
    http.addHeader("Content-Type", "application/json");

    String emailSubject = " EMERGENCY ALERT - Smart Car SOS";
    String emailBody = "Emergency button was pressed! Immediate help required.";

    String json = "{\"to\":\"" + String(emergencyEmail) +
                  "\",\"subject\":\"" + emailSubject +
                  "\",\"text\":\"" + emailBody +
                  "\",\"html\":\"<h2> Smart Car SOS</h2><p>" + emailBody + "</p>\"}";

    int httpCode = http.POST(json);
    if (httpCode > 0) {
      Serial.println("Email sent! Response: " + http.getString());
    } else {
      Serial.println("Failed to send email. Code: " + String(httpCode));
    }

    http.end();
  } else {
    Serial.println("WiFi not connected. Cannot send email.");
  }
}