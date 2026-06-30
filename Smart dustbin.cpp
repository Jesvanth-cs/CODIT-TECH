
#include <Servo.h>

Servo myServo;

const int trigPin = 9;
const int echoPin = 10;
long duration;
int distance;

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  myServo.attach(6);
  myServo.write(0);   // Lid closed

  Serial.begin(9600);
}

void loop() {
  // Send ultrasonic pulse
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Read echo
  duration = pulseIn(echoPin, HIGH);
  distance = duration * 0.034 / 2;

  Serial.print("Distance: ");
  Serial.println(distance);

  // Open lid if hand is within 20 cm
  if (distance > 0 && distance <= 20) {
    myServo.write(90);   // Open lid
    delay(3000);         // Keep open for 3 seconds
    myServo.write(0);    // Close lid
  }

  delay(200);
}