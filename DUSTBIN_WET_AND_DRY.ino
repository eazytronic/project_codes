#include <Servo.h>

Servo s;
const int trigPin = 6;
const int echoPin = 7;
const int soilPin = 5;

long duration;
int distanceCm;
int soil_sensor = 0;

bool handDetected = false;
bool isSorting = false;

unsigned long detectTime = 0;
unsigned long sortStartTime = 0;

const unsigned long waitDuration = 2000;
const unsigned long sortDuration = 1000;

void setup() {
  Serial.begin(9600);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(soilPin, INPUT);
  
  s.attach(4);
  s.write(100);
}

void loop() {
  unsigned long currentMillis = millis();

  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  
  duration = pulseIn(echoPin, HIGH);
  distanceCm = duration * 0.034 / 2;

  soil_sensor = digitalRead(soilPin);

  Serial.print("Distance: ");
  Serial.print(distanceCm);
  Serial.print(" | Soil: ");
  Serial.println(soil_sensor);

  if (!isSorting) {
    if (!handDetected && distanceCm > 0 && distanceCm < 10) {
      handDetected = true;
      detectTime = currentMillis;
    }

    if (handDetected) {
      if (soil_sensor == 0) {
        s.write(150);
        isSorting = true;
        sortStartTime = currentMillis;
      } 
      else if (currentMillis - detectTime >= waitDuration) {
        s.write(60);
        isSorting = true;
        sortStartTime = currentMillis;
      }
    }
  } 
  else {
    if (currentMillis - sortStartTime >= sortDuration) {
      s.write(100);
      isSorting = false;
      handDetected = false;
    }
  }
}
