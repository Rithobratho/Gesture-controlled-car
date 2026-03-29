#include <Arduino.h>
#include <WiFi.h>
#include <WiFiUdp.h>

// --- Access Point Credentials ---
const char* ssid = "RITHOBRATHO_CAR";
const char* password = "password123"; // Must be at least 8 characters

// --- Pin Mapping (ESP32) ---
const int enable_Left = 13;
const int direction_left_forward = 12;
const int direction_left_backward = 14;

const int enable_Right = 25;
const int direction_right_forward = 26;
const int direction_right_backward = 27;

const int ONBOARD_LED = 2;

// --- UDP Settings ---
WiFiUDP udp;
unsigned int localPort = 4210;
char packetBuffer[255];

// --- Motor helper functions (per side) ---

void stopMotors() {
  analogWrite(enable_Left, 0);
  analogWrite(enable_Right, 0);
  digitalWrite(direction_left_forward, LOW);
  digitalWrite(direction_left_backward, LOW);
  digitalWrite(direction_right_forward, LOW);
  digitalWrite(direction_right_backward, LOW);
}

void moveForward() {
  digitalWrite(direction_left_forward, HIGH);
  digitalWrite(direction_left_backward, LOW);
  analogWrite(enable_Left, 200);
  digitalWrite(direction_right_forward, HIGH);
  digitalWrite(direction_right_backward, LOW);
  analogWrite(enable_Right, 200);
}

void moveForwardLeft() {
  digitalWrite(direction_left_forward, HIGH);
  digitalWrite(direction_left_backward, LOW);
  analogWrite(enable_Left, 150);
  digitalWrite(direction_right_forward, HIGH);
  digitalWrite(direction_right_backward, LOW);
  analogWrite(enable_Right, 200);
}

void moveForwardRight() {
  digitalWrite(direction_left_forward, HIGH);
  digitalWrite(direction_left_backward, LOW);
  analogWrite(enable_Left, 200);
  digitalWrite(direction_right_forward, HIGH);
  digitalWrite(direction_right_backward, LOW);
  analogWrite(enable_Right, 150);
}

void moveBackward() {
  digitalWrite(direction_left_forward, LOW);
  digitalWrite(direction_left_backward, HIGH);
  analogWrite(enable_Left, 200);
  digitalWrite(direction_right_forward, LOW);
  digitalWrite(direction_right_backward, HIGH);
  analogWrite(enable_Right, 200);
}

void moveBackwardLeft() {
  digitalWrite(direction_left_forward, LOW);
  digitalWrite(direction_left_backward, HIGH);
  analogWrite(enable_Left, 150);
  digitalWrite(direction_right_forward, LOW);
  digitalWrite(direction_right_backward, HIGH);
  analogWrite(enable_Right, 200);
}

void moveBackwardRight() {
  digitalWrite(direction_left_forward, LOW);
  digitalWrite(direction_left_backward, HIGH);
  analogWrite(enable_Left, 200);
  digitalWrite(direction_right_forward, LOW);
  digitalWrite(direction_right_backward, HIGH);
  analogWrite(enable_Right, 150);
}

void turnLeft() {
  digitalWrite(direction_left_forward, LOW);
  digitalWrite(direction_left_backward, HIGH);
  analogWrite(enable_Left, 180);
  digitalWrite(direction_right_forward, HIGH);
  digitalWrite(direction_right_backward, LOW);
  analogWrite(enable_Right, 180);
}

void turnRight() {
  digitalWrite(direction_left_forward, HIGH);
  digitalWrite(direction_left_backward, LOW);
  analogWrite(enable_Left, 180);
  digitalWrite(direction_right_forward, LOW);
  digitalWrite(direction_right_backward, HIGH);
  analogWrite(enable_Right, 180);
}

void setup() {
  Serial.begin(115200);
  pinMode(enable_Left, OUTPUT);
  pinMode(direction_left_forward, OUTPUT);
  pinMode(direction_left_backward, OUTPUT);
  pinMode(enable_Right, OUTPUT);
  pinMode(direction_right_forward, OUTPUT);
  pinMode(direction_right_backward, OUTPUT);
  pinMode(ONBOARD_LED, OUTPUT);

  stopMotors();

  Serial.println("\nConfiguring Access Point...");
  WiFi.softAP(ssid, password);
  IPAddress myIP = WiFi.softAPIP();
  Serial.print("AP IP address: ");
  Serial.println(myIP);

  digitalWrite(ONBOARD_LED, HIGH); // LED ON means AP is up
  udp.begin(localPort);
}

void loop() {
  delay(100);  // faster command response
  int packetSize = udp.parsePacket();
  if (packetSize) {
    uint8_t cmd;
    udp.read(&cmd, 1);
    Serial.print("Command: ");
    Serial.println(cmd);

    if (cmd == 1) moveForward();
    else if (cmd == 2) moveForwardRight();
    else if (cmd == 3) turnRight();
    else if (cmd == 4) moveBackwardRight();
    else if (cmd == 5) moveBackward();
    else if (cmd == 6) moveBackwardLeft();
    else if (cmd == 7) turnLeft();
    else if (cmd == 8) moveForwardLeft();
    else stopMotors();
  }
}