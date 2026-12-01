#include <WiFi.h>
#include <HTTPClient.h>

// ===============================
// WIFI
// ===============================

const char* WIFI_SSID = "YOUR_WIFI_SSID";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

// ===============================
// THINGSPEAK
// ===============================

String apiKey = "YOUR_THINGSPEAK_WRITE_API_KEY";

// ===============================
// PINS
// ===============================

#define TRIG_PIN 5
#define ECHO_PIN 18
#define BUZZER_PIN 25
#define LED_PIN 2

// ===============================
// TIMERS
// ===============================

unsigned long lastThingSpeakUpdate = 0;

const unsigned long thingSpeakInterval = 20000;  // 20 seconds

unsigned long lastBuzzerToggle = 0;

const unsigned long buzzerFrequencyInterval = 250;  // 2 kHz tone

unsigned long lastBeepChange = 0;

// ===============================
// VARIABLES
// ===============================

float distance = 0;

int buzzerStatus = 0;
int obstacleStatus = 0;

bool buzzerToneState = false;
bool beepActive = false;

// ===============================
// SETUP
// ===============================

void setup() {

  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);

  digitalWrite(TRIG_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(LED_PIN, LOW);

  Serial.println();
  Serial.println("==============================");
  Serial.println("SMART WALKING STICK");
  Serial.println("==============================");

  // WiFi
  Serial.print("Connecting to WiFi");

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  while (WiFi.status() != WL_CONNECTED) {

    delay(500);

    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi Connected!");

  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
}

// ===============================
// MEASURE DISTANCE
// ===============================

void measureDistance() {

  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 30000);

  if (duration == 0) {

    distance = 999;

    Serial.println("Distance: NO ECHO");

    buzzerStatus = 0;
    obstacleStatus = 0;

    beepActive = false;

    digitalWrite(BUZZER_PIN, LOW);
    digitalWrite(LED_PIN, LOW);

    return;
  }

  distance = duration * 0.0343 / 2;

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  // ===============================
  // SAFE
  // ===============================

  if (distance > 60) {

    Serial.println("Status: SAFE");

    obstacleStatus = 0;
    buzzerStatus = 0;

    beepActive = false;

    digitalWrite(BUZZER_PIN, LOW);
    digitalWrite(LED_PIN, LOW);
  }

  // ===============================
  // 30-60 CM
  // ===============================

  else if (distance > 30) {

    Serial.println("Status: OBJECT DETECTED");

    obstacleStatus = 1;
    buzzerStatus = 1;

    digitalWrite(LED_PIN, HIGH);

    beepActive = true;
  }

  // ===============================
  // 10-30 CM
  // ===============================

  else if (distance > 10) {

    Serial.println("Status: OBJECT VERY CLOSE");

    obstacleStatus = 1;
    buzzerStatus = 1;

    digitalWrite(LED_PIN, HIGH);

    beepActive = true;
  }

  // ===============================
  // LESS THAN 10 CM
  // ===============================

  else {

    Serial.println("Status: DANGER - VERY CLOSE!");

    obstacleStatus = 1;
    buzzerStatus = 1;

    digitalWrite(LED_PIN, HIGH);

    beepActive = true;
  }
}

// ===============================
// BUZZER
// ===============================

void updateBuzzer() {

  // No obstacle
  if (!beepActive) {

    digitalWrite(BUZZER_PIN, LOW);

    buzzerToneState = false;

    return;
  }

  // Create 2 kHz tone
  if (micros() - lastBuzzerToggle >= 250) {

    lastBuzzerToggle = micros();

    buzzerToneState = !buzzerToneState;

    digitalWrite(BUZZER_PIN, buzzerToneState);
  }
}

// ===============================
// THINGSPEAK
// ===============================

void sendToThingSpeak() {

  if (WiFi.status() != WL_CONNECTED) {

    Serial.println("WiFi disconnected");

    return;
  }

  HTTPClient http;

  String url = "https://api.thingspeak.com/update?api_key=";

  url += apiKey;

  url += "&field1=";
  url += String(distance);

  url += "&field2=";
  url += String(buzzerStatus);

  url += "&field3=";
  url += String(obstacleStatus);

  Serial.println();
  Serial.println("Sending data to ThingSpeak...");

  http.begin(url);

  int response = http.GET();

  Serial.print("ThingSpeak response: ");
  Serial.println(response);

  String result = http.getString();

  Serial.print("ThingSpeak result: ");
  Serial.println(result);

  http.end();
}

// ===============================
// LOOP
// ===============================

void loop() {

  // 1. Check distance
  measureDistance();

  // 2. Immediately update buzzer
  updateBuzzer();

  // 3. Continue buzzer without blocking
  for (int i = 0; i < 5; i++) {

    updateBuzzer();

    delay(1);
  }

  // 4. Send to ThingSpeak every 20 seconds
  if (millis() - lastThingSpeakUpdate >= thingSpeakInterval) {

    lastThingSpeakUpdate = millis();

    sendToThingSpeak();
  }
}
