const int trigPin = 7;
const int echoPin = 6;
#include <Servo.h>
Servo s;
long duration;
int distanceCm, distanceInch;
void setup()
{
Serial.begin(9600); 
pinMode(trigPin, OUTPUT);
pinMode(echoPin, INPUT);
  s.attach(5);
  s.write(90);
}
void loop()
{
digitalWrite(trigPin, LOW);
delayMicroseconds(2);
digitalWrite(trigPin, HIGH);
delayMicroseconds(10);
digitalWrite(trigPin, LOW);
duration = pulseIn(echoPin, HIGH);
distanceCm= duration*0.034/2;
distanceInch = duration*0.0133/2;
Serial.print("Distance: ");
Serial.println(distanceCm);
delay(10);

if( distanceCm < 10 )
{
    s.write(0);
    delay(100);
}

else
{
    s.write(90);
}
}
