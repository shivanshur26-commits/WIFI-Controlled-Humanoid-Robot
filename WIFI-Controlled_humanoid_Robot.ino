#include <WiFi.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

// -------- TWO I2C BUSES --------
TwoWire I2C_1 = TwoWire(0);
TwoWire I2C_2 = TwoWire(1);

// -------- OLED --------
Adafruit_SSD1306 leftEye(SCREEN_WIDTH, SCREEN_HEIGHT, &I2C_1, -1);
Adafruit_SSD1306 rightEye(SCREEN_WIDTH, SCREEN_HEIGHT, &I2C_2, -1);

// -------- WIFI --------
const char* ssid = "DIP-XPON-2.4G";
const char* password = "12345678";
WiFiServer server(80);

// -------- MOTOR PINS --------
int IN1 = 26;
int IN2 = 27;
int IN3 = 14;
int IN4 = 12;

int ENA = 25;
int ENB = 33;

// -------- MOUTH LED --------
int mouth = 4;

// -------- BLINK --------
unsigned long previousBlink = 0;
int blinkInterval = 4000;
bool eyeClosed = false;

void setup() {
  Serial.begin(115200);

  // -------- MOTOR --------
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  digitalWrite(ENA, HIGH);
  digitalWrite(ENB, HIGH);

  // -------- LED --------
  pinMode(mouth, OUTPUT);

  // -------- OLED --------
  I2C_1.begin(21, 22);  // SDA, SCL
  I2C_2.begin(18, 19);

  if (!leftEye.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("Left OLED failed");
  }
  if (!rightEye.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("Right OLED failed");
  }

  drawOpenEyes();

  // -------- WIFI --------
  WiFi.softAP(ssid, password);
  server.begin();

  Serial.println("Robot Ready");
  Serial.println(WiFi.softAPIP());  // should be 192.168.4.1
}

void loop() {

  // ===== EYE BLINK =====
  if (millis() - previousBlink > blinkInterval) {
    previousBlink = millis();

    if (!eyeClosed) {
      drawClosedEyes();
      eyeClosed = true;
    } else {
      drawOpenEyes();
      eyeClosed = false;
    }
  }

  // ===== WIFI CONTROL =====
  WiFiClient client = server.available();

  if (client) {
    Serial.println("Client Connected");

    String request = "";

    while (client.connected()) {
      if (client.available()) {
        char c = client.read();
        request += c;

        if (c == '\n') break;
      }
    }

    Serial.println(request);

    // -------- COMMANDS --------
    if (request.indexOf("GET /forward") != -1) forward();
    else if (request.indexOf("GET /backward") != -1) backward();
    else if (request.indexOf("GET /left") != -1) left();
    else if (request.indexOf("GET /right") != -1) right();
    else if (request.indexOf("GET /stop") != -1) stopRobot();

    // -------- WEB PAGE --------
    client.println("HTTP/1.1 200 OK");
    client.println("Content-type:text/html");
    client.println("Connection: close");
    client.println();

    client.println("<html><body style='text-align:center;'>");
    client.println("<h1>Humanoid Robot</h1>");

    client.println("<a href='/forward'><button style='width:120px;height:60px;'>Forward</button></a><br><br>");

    client.println("<a href='/left'><button style='width:100px;height:60px;'>Left</button></a>");
    client.println("<a href='/stop'><button style='width:100px;height:60px;'>Stop</button></a>");
    client.println("<a href='/right'><button style='width:100px;height:60px;'>Right</button></a><br><br>");

    client.println("<a href='/backward'><button style='width:120px;height:60px;'>Backward</button></a>");

    client.println("</body></html>");

    delay(1);
    client.stop();
    Serial.println("Client Disconnected");
  }
}

// ===== EYES =====
void drawOpenEyes() {
  leftEye.clearDisplay();
  rightEye.clearDisplay();

  leftEye.fillCircle(64, 32, 15, WHITE);
  rightEye.fillCircle(64, 32, 15, WHITE);

  leftEye.display();
  rightEye.display();
}

void drawClosedEyes() {
  leftEye.clearDisplay();
  rightEye.clearDisplay();

  leftEye.fillRect(30, 30, 70, 5, WHITE);
  rightEye.fillRect(30, 30, 70, 5, WHITE);

  leftEye.display();
  rightEye.display();
}

// ===== MOTOR =====
void forward() {
  digitalWrite(IN1,HIGH);
  digitalWrite(IN2,LOW);
  digitalWrite(IN3,HIGH);
  digitalWrite(IN4,LOW);
  digitalWrite(mouth,HIGH);
}

void backward() {
  digitalWrite(IN1,LOW);
  digitalWrite(IN2,HIGH);
  digitalWrite(IN3,LOW);
  digitalWrite(IN4,HIGH);
  digitalWrite(mouth,HIGH);
}

void left() {
  digitalWrite(IN1,LOW);
  digitalWrite(IN2,HIGH);
  digitalWrite(IN3,HIGH);
  digitalWrite(IN4,LOW);
}

void right() {
  digitalWrite(IN1,HIGH);
  digitalWrite(IN2,LOW);
  digitalWrite(IN3,LOW);
  digitalWrite(IN4,HIGH);
}

void stopRobot() {
  digitalWrite(IN1,LOW);
  digitalWrite(IN2,LOW);
  digitalWrite(IN3,LOW);
  digitalWrite(IN4,LOW);
  digitalWrite(mouth,LOW);
}