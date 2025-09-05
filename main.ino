#include "sensors.h"
#include "ble.h"
#include "config.h"

bool isCalibrated = false;

int fingers_closed = 0; // a flag that represents if the hand is opened or closed


#define NUM_SENSORS 4

Sensor sensors[NUM_SENSORS] = {
    {33, 27, 0, 0, 0, 0, 0, 0, false, 0.0, 100, "front"},        // front1
    {25, 34, 0, 0, 0, 0, 0, 0, false, 0.0, 100, "back"},         // back1
    {32, 39, 0, 0, 0, 0, 0, 0, false, 0.0, 100, "left"},         // left1
    {12, 13, 0, 0, 0, 0, 0, 0, false, 0.0, 100, "right"}      // right1
};


void setup() {
  ESP.getFreeHeap();
  // SerialBT.begin("ESP32_BT");
  // InitBLE();
  // t_scan = millis();
  Serial.begin(115200);
  delay(1000);
  initSensors(sensors, NUM_SENSORS);
  Serial.println("Smart Insole Initialized...");
  Serial.println("Front\tBack\tLeft\tRight"); 
  t_disconnected = millis();
}

void loop() {
  // if (doConnect == true) { //TRUE when we scanned and found the desired BLE server
  //   if (connectToServer()) Serial.println("We are now connected to the BLE Server."); // connect to the server. TRUE if connection was established
  //   else Serial.println("We have failed to connect to the server; there is nothin more we will do.");
  //   doConnect = false; //no need to reconnect to the server
  // }
  bool connected = 1; //FIXME
  if (connected) {
    int switch_value = correctedRead(int(analogRead(pin_switch)));
    if(switch_value == 4095){
      Serial.print("\npin switch is acive");
      Serial.println(correctedRead(analogRead(pin_switch)));
      if (isCalibrated) {
        Serial.println("Calibrated already!");
      }
      //caliberation
      else {
        // Phase 1: Baseline
        Serial.println("STEP 1: Stand still (neutral)");
        delay(5000);
        calibrateNeutral(sensors, NUM_SENSORS, CALIB_SAMPLES);
        Serial.println("Baseline calibration done.\n");

        // Phase 2: Max pressure per sensor
        for (int i = 0; i < NUM_SENSORS; i++) {
          Serial.print("STEP 2: Press your ");
          Serial.println(sensors[i].label);
          delay(4000);
          calibrateMaxPressure(&sensors[i], CALIB_SAMPLES);
        }

        Serial.println("✅ All calibration complete.\n");
        isCalibrated = true;  // Only calibrate once
        delay(1000);
        return; // Skip this loop and restart fresh
      }
      // Normal operation
      readNormalizedSensorValues(sensors, NUM_SENSORS, READ_SAMPLES);

      // debuggraph
      // Print normalized values (already averaged internally)
      Serial.print(sensors[0].normalizedValue); Serial.print("\t"); // Front
      Serial.print(sensors[1].normalizedValue); Serial.print("\t"); // Back
      Serial.print(sensors[2].normalizedValue); Serial.print("\t"); // Left
      Serial.println(sensors[3].normalizedValue);                   // Right

    //////
    delay(50); // Small delay for stability
      if(sensors[FRONT].isPressed){
          Serial.print("➡ ");
          Serial.print(sensors[FRONT].label);
          Serial.print(" pressed (");
          Serial.print(sensors[FRONT].normalizedValue, 2);
          Serial.println(")");

          if (fingers_closed) {
            // pRemoteCharExecute->writeValue(open_task,open_task[0]); // sends the command to the hand
            Serial.println("OPEN Message was sent");
            fingers_closed=0;
            delay(1500); // the delay is used in order to not stop the closing or opening of the hand by accidentl overwriting the current messege
          }
          else {
            // pRemoteCharExecute->writeValue(close_task,close_task[0]);
            Serial.println("CLOSE Message was sent");
            fingers_closed=1;
            delay(1500);
          }
      }
      for (int i = 0; i < NUM_SENSORS; i++) {
        if (sensors[i].isPressed) {
          Serial.print("➡ ");
          Serial.print(sensors[i].label);
          Serial.print(" pressed (");
          Serial.print(sensors[i].normalizedValue, 2);
          Serial.println(")");
        }
      }

      delay(100);
    }
  }
}

