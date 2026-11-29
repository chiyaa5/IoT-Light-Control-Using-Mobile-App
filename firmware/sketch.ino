#define BLYNK_TEMPLATE_ID "TMPL3oHsbT7je"
#define BLYNK_TEMPLATE_NAME "IoT Light Control via Mobile App"
#define BLYNK_AUTH_TOKEN "xW7HuQNuj-4Oc8fiuhPsKrWZcIK8eWWt"

#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include "ThingSpeak.h"

// Wokwi Virtual Wi-Fi Credentials
char ssid[] = "Wokwi-GUEST";
char pass[] = "";
unsigned long myChannelNumber =3596878; 
const char* myWriteAPIKey = "V43UGBR7YSC4P1G0";

#define RELAY_PIN 5 // GPIO 5 (D5 on Wokwi ESP32)

WiFiClient tsClient;
int currentLightState = 0;
bool stateChanged = false;


BLYNK_WRITE(V0) {
  int value = param.asInt();
  digitalWrite(RELAY_PIN, value);
  Serial.println(value ? "Relay ON" : "Relay OFF");

  currentLightState = value;
  stateChanged = true; // Flag to update ThingSpeak in loop()
}

// Syncs the button state if the board restarts
BLYNK_CONNECTED() {
  Blynk.syncVirtual(V0);
}

void setup() {
  Serial.begin(115200);
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW);

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
  ThingSpeak.begin(tsClient);
}

void loop() {
  Blynk.run();

  // Log the updated state to ThingSpeak whenever the switch changes
  if (stateChanged) {
    int response = ThingSpeak.writeField(myChannelNumber, 1, currentLightState, myWriteAPIKey);
    if (response == 200) {
      Serial.println("ThingSpeak updated successfully!");
    } else {
      Serial.println("ThingSpeak update error (HTTP " + String(response) + ")");
    }
    stateChanged = false;
  }
}
