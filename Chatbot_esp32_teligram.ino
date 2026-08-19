#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>

// ================= WiFi =================
const char* ssid = "ims";
const char* password = "112345678";

// ================= Telegram =================
#define BOT_TOKEN "8826894388:AAFcIa_tE_yElGnrjtc_-dVlXbn7Q0-92QQ"
#define CHAT_ID "1560947720"

// ================= Telegram Setup =================
WiFiClientSecure client;
UniversalTelegramBot bot(BOT_TOKEN, client);

void setup() {
  Serial.begin(115200);
  delay(1000);

  // Connect to WiFi
  Serial.println();
  Serial.print("Connecting to WiFi");

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi Connected!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  // For HTTPS connection
  client.setInsecure();

  Serial.println();
  Serial.println("=================================");
  Serial.println("Telegram Ready!");
  Serial.println("Type a message and press Enter:");
  Serial.println("=================================");
}

void loop() {

  // Check Serial Monitor
  if (Serial.available()) {

    String message = Serial.readStringUntil('\n');
    message.trim();

    // Don't send empty messages
    if (message.length() > 0) {

      Serial.print("Sending: ");
      Serial.println(message);

      bool sent = bot.sendMessage(CHAT_ID, message, "");

      if (sent) {
        Serial.println("✅ Message sent to Telegram!");
      } 
      else {
        Serial.println("❌ Failed to send message!");
      }

      Serial.println("---------------------------------");
      Serial.println("Type another message:");
    }
  }
}