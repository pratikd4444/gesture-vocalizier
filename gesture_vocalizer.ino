#include <BluetoothSerial.h>

BluetoothSerial SerialBT;
// 3 Flex Sensor Pins
const int flexPins[3] = {32, 33, 34};

// Change these after checking actual sensor readings
int thresholds[3] = {350, 350, 350};

// Bluetooth messages for STRAIGHT
const char* straightMessages[3] = {
  "S1_STRAIGHT",
  "S2_STRAIGHT",
  "S3_STRAIGHT"
};

// Bluetooth messages for BEND
const char* bendMessages[3] = {
  "S1_BEND",
  "S2_BEND",
  "S3_BEND"
};

// Store previous sensor states
bool lastBent[3] = {false, false, false};
bool initialized[3] = {false, false, false};

// Read sensor multiple times for stable values
int readFlex(int pin) {
  long total = 0;

  for (int j = 0; j < 10; j++) {
    total += analogRead(pin);
    delay(5);
  }

  return total / 10;
}

void setup() {
  Serial.begin(115200);

  analogReadResolution(12);

  for (int i = 0; i < 3; i++) {
    analogSetPinAttenuation(flexPins[i], ADC_11db);
  }

  SerialBT.begin("Gesture_Vocalizer");

  Serial.println("Gesture Vocalizer Started");
  Serial.println("Bluetooth Ready!");
}

void loop() {

  for (int i = 0; i < 3; i++) {

    int value = readFlex(flexPins[i]);

    // With flex sensor to 3.3V and 10k to GND,
    // bending usually decreases ADC value
    bool bent = value < thresholds[i];

    Serial.print("Sensor ");
    Serial.print(i + 1);
    Serial.print(" = ");
    Serial.println(value);

    // Send message only when state changes
    if (!initialized[i] || bent != lastBent[i]) {

      if (bent) {
        SerialBT.println(bendMessages[i]);
        Serial.print("Sent: ");
        Serial.println(bendMessages[i]);
      }
      else {
        SerialBT.println(straightMessages[i]);
        Serial.print("Sent: ");
        Serial.println(straightMessages[i]);
      }

      lastBent[i] = bent;
      initialized[i] = true;
    }
  }

  delay(200);
}