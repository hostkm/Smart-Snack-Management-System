#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <DHT.h>

// ================= WIFI =================
const char* ssid = "********";
const char* password = "********";

// =============== FLASK SERVER ============
const char* flaskURL = "http://YOUR PC IP ADDRESS:5000/process"; 
// Replace IP accordingly

// =============== HARDWARE PINS ===========
#define LED_WARN 15   // LED for temperature warning
#define LED_OK   2    // LED for item selection confirmation

#define DHTPIN 4
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// ========================================
void setup() {
  Serial.begin(115200);

  pinMode(LED_WARN, OUTPUT);
  pinMode(LED_OK, OUTPUT);
  digitalWrite(LED_WARN, LOW);
  digitalWrite(LED_OK, LOW);

  dht.begin();

  Serial.println("\n=====================================");
  Serial.println("   SMART SNACK MANAGEMENT SYSTEM");
  Serial.println("        (Prototype Version)");
  Serial.println("=====================================\n");

  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi Connected!\n");
}

// ========================================
void loop() {
  float temp = dht.readTemperature();

  Serial.println("--------- MACHINE STATUS ---------");
  Serial.print("Current Temperature: ");
  Serial.print(temp);
  Serial.println(" °C");

  bool highTemp = (temp > 40);
  
  if (highTemp) {
    Serial.println("⚠ WARNING: MACHINE TEMPERATURE TOO HIGH!");
    blinkWarningLED();
  } else {
    digitalWrite(LED_WARN, LOW);
  }

  Serial.println("-----------------------------------\n");

  // Mode selection
  Serial.println("===== MAIN MENU =====");
  Serial.println("1 - User Mode");
  Serial.println("2 - Guest Mode");
  Serial.print("Enter choice: ");

  while (!Serial.available());
  int mode = Serial.parseInt();
  Serial.read();

  String nfcID = "";

  if (mode == 1) {
    Serial.println("\nEnter NFC ID (X / Y / Z): ");
    while (!Serial.available());
    nfcID = Serial.readStringUntil('\n');
    nfcID.trim();
  }

  sendRequest(mode, nfcID, temp, highTemp);
  delay(2500);
}

// ========================================
void blinkWarningLED() {
  digitalWrite(LED_WARN, HIGH);
  delay(200);
  digitalWrite(LED_WARN, LOW);
  delay(200);
}

// ========================================
void sendRequest(int mode, String id, float temp, bool warn) {
  StaticJsonDocument<256> doc;
  doc["mode"] = mode;
  doc["id"] = id;
  doc["temperature"] = temp;
  doc["warning"] = warn ? "HIGH_TEMP" : "NORMAL";

  String json;
  serializeJson(doc, json);

  HTTPClient http;
  http.begin(flaskURL);
  http.addHeader("Content-Type", "application/json");

  int httpCode = http.POST(json);

  if (httpCode == 200) {
    parseResponse(http.getString());
  } else {
    Serial.println("Server error.");
  }

  http.end();
}

// ========================================
void parseResponse(String response) {
  StaticJsonDocument<512> doc;
  if (deserializeJson(doc, response)) {
    Serial.println("Invalid JSON response");
    return;
  }

  Serial.println("\n===== TREND ITEMS =====");
  for (auto item : doc["trend"].as<JsonArray>()) {
    Serial.println((const char*)item);
  }

  Serial.println("\n===== RECOMMENDED ITEMS =====");
  for (auto item : doc["recommended"].as<JsonArray>()) {
    Serial.println((const char*)item);
  }

  selectItem();
}

// ========================================
void selectItem() {
  Serial.println("\nSelect item to purchase:");
  Serial.println("1 - Chips");
  Serial.println("2 - Cookies");
  Serial.println("3 - Juice");
  Serial.print("Enter: ");

  while (!Serial.available());
  char c = Serial.read();
  Serial.read();

  digitalWrite(LED_OK, HIGH);
  delay(1000);
  digitalWrite(LED_OK, LOW);

  Serial.println("\nPurchase successful!\n");
}
