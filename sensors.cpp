#include <Arduino.h>
#include "sensors.h"


int correctedRead(int x){
  return (4095 - x);
}

int analogRead_aux(Sensor sensor) {
    int val1 = correctedRead(analogRead(sensor.pin1));
    int val2 = correctedRead(analogRead(sensor.pin2));
    return (val1 + val2) / 2;
}

void initSensors(Sensor sensors[], int count) {
    for (int i = 0; i < count; i++) {
        pinMode(sensors[i].pin1, INPUT);
        pinMode(sensors[i].pin2, INPUT);
        sensors[i].avg = 0;
        sensors[i].maxAvg = 0;
        sensors[i].absoluteMax = 0;
        sensors[i].realTimeAvg = 0;
        sensors[i].isPressed = false;
    }
}

void calibrateSensors(Sensor sensors[], int count) {
    for (int i = 0; i < count; i++) {
        int total = 0;
        for (int j = 0; j < 100; j++) {
            total += analogRead_aux(sensors[i]);
            delay(5);
        }
        sensors[i].baseline = total / 100;
    }
}

void readSensorValues(Sensor sensors[], int count) {
    for (int i = 0; i < count; i++) {
        int total = 0;
        for (int j = 0; j < 10; j++) {
            total += analogRead_aux(sensors[i]);
            delay(2);
        }
        sensors[i].realTimeAvg = total / 10;
        sensors[i].isPressed = sensors[i].realTimeAvg < (sensors[i].baseline - 100); // example threshold
    }
}

void calibrateNeutral(Sensor sensors[], int count, int samples) {
    for (int i = 0; i < count; i++) {
        long total = 0;
        Serial.print("Calibrating neutral for sensor: ");
        Serial.println(sensors[i].label);

        for (int j = 0; j < samples; j++) {
            total += analogRead_aux(sensors[i]);
            delay(2);
        }
        sensors[i].baseline = total / samples;
        Serial.print("Baseline: ");
        Serial.println(sensors[i].baseline);
    }
}

void calibrateMaxPressure(Sensor* sensor, int samples) {
    long total = 0;
    Serial.print("Apply pressure on: ");
    Serial.println(sensor->label);
    delay(2000);  // Give user time

    for (int j = 0; j < samples; j++) {
        total += analogRead_aux(*sensor);
        delay(2);
    }
    sensor->maxValue = total / samples;
    Serial.print("Max value: ");
    Serial.println(sensor->maxValue);
}

void readNormalizedSensorValues(Sensor sensors[], int count, int samples) {
    for (int i = 0; i < count; i++) {
        long total = 0;
        for (int j = 0; j < samples; j++) {
            total += analogRead_aux(sensors[i]);
            delay(2);
        }
        sensors[i].realTimeAvg = total / samples;

        int range = sensors[i].maxValue - sensors[i].baseline;
        if (range <= 0) range = 1;  // Avoid division by zero

        sensors[i].normalizedValue = (float)(sensors[i].realTimeAvg - sensors[i].baseline) / range;
        if (sensors[i].normalizedValue < 0) sensors[i].normalizedValue = 0;
        if (sensors[i].normalizedValue > 1) sensors[i].normalizedValue = 1;
        sensors[i].isPressed = (sensors[i].normalizedValue > 0.4); // adjustable threshold
    }

}

