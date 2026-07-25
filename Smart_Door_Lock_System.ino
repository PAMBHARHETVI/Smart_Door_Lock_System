#include <WiFi.h>
#include <HTTPClient.h>
#include <ESP32Servo.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// WiFi (Hotspot from Phone 1)
const char* ssid = "Pambhar";
const char* password = "Phetvi@3110";

// Google Script
String scriptURL = "https://script.google.com/macros/s/AKfycbzL7EP_VXovRFqrqTkrF5FBfy28YlxExhRsUZqpogdjg0y4tw4m-GgfpvlvgguvoYmu/exec";

WiFiServer server(80);

// Servo
Servo myServo;
int servoPin = 23;

// LCD (0x27 or 0x3F)
LiquidCrystal_I2C lcd(0x27, 16, 2);

// HTML Page
String htmlPage =
"<!DOCTYPE html><html>"
"<head>"
"<meta name='viewport' content='width=device-width, initial-scale=1'>"
"<style>"
"body { font-family: Arial; background:#f2f2f2; display:flex; justify-content:center; align-items:center; height:100vh; margin:0; }"
".box { background:white; padding:25px; border-radius:10px; box-shadow:0 0 10px rgba(0,0,0,0.1); text-align:center; }"
"input { padding:10px; margin:8px 0; width:200px; border:1px solid #ccc; border-radius:5px; }"
"button { padding:10px 20px; border:none; background:#28a745; color:white; border-radius:5px; }"
".error { color:red; font-size:14px; }"
"</style>"
"</head>"

"<body>"
"<div class='box'>"
"<h2>Smart Door Lock</h2>"

"<form method='POST' action='/login'>"

"<input type='text' name='user' placeholder='Username'><br>"
"<input type='password' name='pass' placeholder='Password'><br>"

"   "   // 🔥 THIS IS IMPORTANT

"<button type='submit'>Login</button>"

"</form>"
"</div>"
"</body></html>";
void setup() {
  Serial.begin(115200);

  // LCD
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0,0);
  lcd.print("System Starting");

  // Servo
  myServo.attach(23);
  myServo.write(0);

  // Hybrid mode
  WiFi.mode(WIFI_AP_STA);

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) delay(500);

  WiFi.softAP("ESP32_Door", "12345678");

  lcd.clear();
  lcd.print("Ready");
  delay(1000);

  server.begin();
}

void loop() {
  WiFiClient client = server.available();

  if (client) {
    String request = client.readString();

    if (request.indexOf("GET / ") >= 0) {
      client.println("HTTP/1.1 200 OK");
      client.println("Content-type:text/html\n");
      client.println(htmlPage);
    }

    if (request.indexOf("POST /login") >= 0) {

      int bodyIndex = request.indexOf("\r\n\r\n");
      String body = request.substring(bodyIndex + 4);

      String user = "";
      String pass = "";

      int u = body.indexOf("user=");
      int p = body.indexOf("&pass=");

      if (u >= 0 && p >= 0) {
        user = body.substring(u + 5, p);
        pass = body.substring(p + 6);
      }

      HTTPClient http;
      String url = scriptURL + "?user=" + user + "&pass=" + pass;

      http.begin(url);
      http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);

      int code = http.GET();

      if (code > 0) {
        String response = http.getString();

        if (response == "OK") {

          Serial.println("UNLOCKED");

          // ✅ LCD SUCCESS
          lcd.clear();
          lcd.setCursor(0,0);
          lcd.print(user);
          lcd.setCursor(0,1);
          lcd.print("logged in");

          // 🔓 Servo
          myServo.write(90);
          delay(10000);

          // 🔒 Lock
          myServo.write(0);

          lcd.clear();
          lcd.print("Locked");

          String page = htmlPage;
page.replace("%ERROR%", "");

client.println("HTTP/1.1 200 OK");
client.println("Content-type:text/html\n");
client.println(page);

        } else {

          // ❌ LCD FAIL
lcd.clear();
lcd.print("Login Failed");

String page = htmlPage;
page.replace("   ", "<p class='error'>Wrong Credentials</p>");

// ✅ Send response only once
client.println("HTTP/1.1 200 OK");
client.println("Content-type:text/html");
client.println();
client.println(page);
        }
      }

      http.end();
    }

    client.stop();
  }
}