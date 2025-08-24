#include <Servo.h>  
 
Servo servo;   
 
int trigPin = 8; 
int echoPin = 9; 
int servoPin = 13; 

 
long duration, distance; 
long averDist[3]; 
void setup() { 
  Serial.begin(9600); 
  servo.attach(servoPin); 
  pinMode(trigPin, OUTPUT); 
  pinMode(echoPin, INPUT); 
  servo.write(0); 
  delay(100); 
  servo.detach(); 
} 
void measure() { 
  digitalWrite(trigPin, LOW); 
  delayMicroseconds(5); 
  digitalWrite(trigPin, HIGH); 
  delayMicroseconds(15); 
  digitalWrite(trigPin, LOW); 
 
 
  duration = pulseIn(echoPin, HIGH); 
  distance = (duration / 2) / 29.1; // convert to cm 
} 
void loop() { 
  for (int i = 0; i < 3; i++) { 
    measure(); 
    averDist[i] = distance; 
    delay(10); 
  } 
  
  distance = (averDist[0] + averDist[1] + averDist[2]) / 3; 


  Serial.print("Distance: "); 
  Serial.println(distance); 
  if (distance <= 30) { 
    servo.attach(servoPin); 
    delay(5); 
    servo.write(150); 
    delay(3500); 
  } 
  else { 
    servo.attach(servoPin); 
    servo.write(0); 
    delay(1500); 
    servo.detach(); 
  } 
}