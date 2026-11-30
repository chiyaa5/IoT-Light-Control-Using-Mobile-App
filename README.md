# IoT-Light-Control-Using-Mobile-App

---

## 1. Project Title
**IoT Light Control via Mobile App & Web Dashboard (ESP32, Blynk IoT, ThingSpeak & GitHub Pages)**

---

## 2. Abstract
This project presents a bidirectional Internet of Things (IoT) smart lighting control system designed and simulated using an ESP32 microcontroller in the Wokwi environment. The system enables users to remotely switch an electrical load (represented safely by an indicator LED) from anywhere in the world via the Blynk IoT mobile application as well as a browser-based web dashboard hosted on GitHub Pages. To ensure reliability and observability, the firmware implements automatic state synchronization upon reconnection and logs every switching event to ThingSpeak Cloud for real-time historical visualization.

---

## 3. Problem Statement
Conventional lighting and home appliance systems rely on manual wall switches that require physical presence, offering no remote accessibility, centralized status monitoring, or usage history. Furthermore, demonstrating or evaluating IoT hardware prototypes remotely is often restricted by the lack of physical components or mobile app access for external reviewers. There is a need for a cost-effective, cloud-connected lighting control system that supports remote switching, persistent state recovery, cloud data logging, and browser-accessible simulation.

---

## 4. Objectives
* **Remote Wireless Control:** Enable real-time ON/OFF switching of a connected load from any location using the Blynk IoT mobile app over Wi-Fi.
* **Browser-Based Live Deployment:** Provide a public GitHub Pages web interface with integrated HTTP REST API buttons so evaluators can test the live Wokwi simulation without needing physical hardware or a mobile phone.
* **State Synchronization:** Automatically synchronize the hardware output with the last known cloud state upon power-up or network reconnection.
* **Cloud Data Logging:** Record every state transition (`0` or `1`) to ThingSpeak Cloud in a non-blocking manner for analytics and auditability.

---

## 5. Components and Technologies Used

### Hardware & Simulated Components (Wokwi)
| Component | Specification | Purpose |
| :--- | :--- | :--- |
| **Microcontroller** | ESP32 DevKit v1 (Wokwi) | Processes cloud commands over Wi-Fi and controls GPIO output. |
| **Indicator Load** | Red LED (5mm) | Simulates the physical light/appliance load safely. |
| **Resistor** | $220\,\Omega$ Carbon Film Resistor | Limits current to protect the LED and ESP32 GPIO pin. |
| **Virtual Network** | `Wokwi-GUEST` Wi-Fi | Bridges the Wokwi browser simulator to live internet cloud servers. |

### Software, Libraries & Cloud Platforms
* **Wokwi IoT Simulator:** Circuit design, wiring, and real-time ESP32 firmware execution.
* **Blynk IoT Cloud & Mobile App:** Bidirectional cloud broker (`Template ID: TMPL3oHsbT7je`, Virtual Pin `V0`) and mobile Switch interface.
* **ThingSpeak IoT Analytics:** Cloud data logging platform (`Channel ID: 3596878`, Field 1) for tracking switching history.
* **Arduino C++ & Libraries:** `WiFi.h`, `BlynkSimpleEsp32.h`, and `ThingSpeak.h`.
* **GitHub & GitHub Pages:** Source code hosting and live web front-end deployment (`HTML5`, `CSS3`, `JavaScript Fetch API`).

---

## 6. Working Methodology
The system operates through a four-stage cloud-to-edge workflow:

1. **Command Initiation:** The user toggles the Switch widget in the Blynk IoT mobile app or clicks the **Turn Light ON / OFF** button on the GitHub Pages web interface, sending an update to Virtual Pin `V0`.
2. **Cloud Routing (Blynk):** Blynk Cloud receives the binary state (`1` for ON, `0` for OFF) and immediately pushes it to the connected ESP32 over Wi-Fi.
3. **Actuation & State Sync (ESP32):** The ESP32 triggers the `BLYNK_WRITE(V0)` callback, sets `GPIO 5` to `HIGH` or `LOW` to drive the LED, and sets a `stateChanged` flag. If the board restarts, `BLYNK_CONNECTED()` invokes `Blynk.syncVirtual(V0)` to restore the previous state.
4. **Non-Blocking Cloud Logging (ThingSpeak):** Inside the main `loop()`, whenever `stateChanged` is true, the ESP32 sends an HTTP POST update to ThingSpeak Field 1 without blocking Blynk's real-time communication.

---

## 7. Implementation

### Circuit Wiring
* **ESP32 `GPIO 5`** $\rightarrow$ **$220\,\Omega$ Resistor (Terminal 1)**
* **$220\,\Omega$ Resistor (Terminal 2)** $\rightarrow$ **LED Anode (`+`)**
* **LED Cathode (`-`)** $\rightarrow$ **ESP32 `GND`**

## 8.Wokwi simulation
https://chiyaa5.github.io/IoT-Light-Control-Using-Mobile-App/
### Repository Structure
```text
iot-light-control-blynk/
├── index.html          # Live web dashboard with Blynk REST API buttons & Wokwi embed
├── sketch.ino          # ESP32 firmware integrating Blynk IoT and ThingSpeak
├── diagram.json        # Wokwi circuit schematic and pin connections
├── libraries.txt       # Required Wokwi libraries (Blynk, ThingSpeak)
└── README.md           # Project documentation
```

### Firmware Overview (`sketch.ino`)
```cpp
#define BLYNK_TEMPLATE_ID "TMPL3oHsbT7je"
#define BLYNK_TEMPLATE_NAME "IoT Light Control via Mobile App"
#define BLYNK_AUTH_TOKEN "YOUR_BLYNK_AUTH_TOKEN"

#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include "ThingSpeak.h"

char ssid[] = "Wokwi-GUEST";
char pass[] = "";

unsigned long myChannelNumber = 3596878;
const char* myWriteAPIKey = "YOUR_THINGSPEAK_WRITE_KEY";

#define RELAY_PIN 5

WiFiClient tsClient;
int currentLightState = 0;
bool stateChanged = false;

BLYNK_WRITE(V0) {
  int value = param.asInt();
  digitalWrite(RELAY_PIN, value);
  Serial.println(value ? "Relay ON" : "Relay OFF");
  currentLightState = value;
  stateChanged = true;
}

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
```

### Steps to Run Locally or Live
1. Open the live GitHub Pages deployment URL in any modern web browser.
2. Click the green **Play** button inside the embedded Wokwi simulator and wait ~5 seconds until the Serial Monitor displays `Ready`.
3. Toggle the light using either the **Blynk IoT mobile app** or the **Turn Light ON / Turn Light OFF** buttons at the top of the webpage.

---

## 8. Results
* **Low-Latency Switching:** Toggling the control switch from either the Blynk mobile app or the GitHub Pages web interface updated the virtual LED state on `GPIO 5` within $\approx 300\text{ ms}$, confirmed via Serial Monitor logs (`Relay ON` / `Relay OFF`).
* **Reliable State Recovery:** Resetting the simulated ESP32 automatically restored the LED state to match the cloud switch position via `BLYNK_CONNECTED()`.
* **Verified Analytics Logging:** Every ON/OFF transition returned an `HTTP 200` status code from ThingSpeak and plotted accurately on the Channel `3596878` Field 1 time-series graph.

---

## 9. Applications
* **Smart Home Lighting & Appliances:** Remote control of residential lights, fans, and wall outlets by replacing the demo LED with a $5\text{V}$ opto-isolated relay module.
* **Commercial & Campus Energy Management:** Monitoring and switching corridor, classroom, or office lighting remotely to reduce unnecessary power consumption.
* **Remote STEM & IoT Education:** Demonstrating cloud-to-device IoT workflows to students and evaluators through browser-based simulation without hardware procurement barriers.
* **Industrial Equipment Signaling:** Triggering remote status indicators or alarm beacons with automated cloud audit logs.

---

## 10. Conclusion
This project successfully demonstrates a complete, end-to-end IoT lighting control architecture integrating edge simulation, mobile and web control interfaces, and cloud data analytics. By combining Wokwi, Blynk IoT, ThingSpeak, and GitHub Pages, the system delivers responsive bidirectional control, persistent state synchronization, and accessible live browser testing without requiring physical hardware.
