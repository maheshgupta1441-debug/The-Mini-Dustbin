#include <ESP32Servo.h>

#define TRIG_PIN 5
#define ECHO_PIN 18
#define SERVO_PIN 13
#define LED_PIN 27

Servo lidServo;

long duration;
int distance;

void setup() {

  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  pinMode(LED_PIN, OUTPUT);

  lidServo.attach(SERVO_PIN);

  // Start with lid closed
  lidServo.write(0);

  // LED OFF initially
  digitalWrite(LED_PIN, LOW);

  Serial.println("Smart Dustbin Ready");
}

void loop() {

  // Ultrasonic trigger pulse
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  // Read echo
  duration = pulseIn(ECHO_PIN, HIGH);

  // Convert to distance
  distance = duration * 0.034 / 2;

  Serial.print("Distance: ");
  Serial.println(distance);

  // If hand detected
  if (distance > 0 && distance < 15) {

    // Open lid
    lidServo.write(90);

    // Turn ON LED
    digitalWrite(LED_PIN, HIGH);

    delay(3000);

    // Close lid
    lidServo.write(0);

    // Turn OFF LED
    digitalWrite(LED_PIN, LOW);
  }

  delay(200);
}
