// sensors.h

#ifndef SENSORS_H
#define SENSORS_H

// #include <Arduino.h>

typedef struct {
    int pin1;
    int pin2;
    int avg;
    int maxAvg;
    int absoluteMax;
    int realTimeAvg;
    int baseline;
    int maxValue;
    bool isPressed;
    float normalizedValue;
    int thresholdOffset;
    const char* label;
} Sensor;

void calibrateNeutral(Sensor sensors[], int count, int samples);
void calibrateMaxPressure(Sensor* sensor, int samples);
void readNormalizedSensorValues(Sensor sensors[], int count, int samples);

int analogRead_aux(int pin1, int pin2);

void initSensors(Sensor sensors[], int count);
void calibrateSensors(Sensor sensors[], int count);
void readSensorValues(Sensor sensors[], int count);
bool checkThreshold(Sensor* sensor, float percentage); // optional helper

int analogReadAux(int x);
int correctedRead(int x);
#endif
