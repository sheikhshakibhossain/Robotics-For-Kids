// Smart Obstacle Avoiding Robot
// Drives forward, and when the ultrasonic sensor sees something too close,
// it stops, backs up, turns, and keeps exploring.

const int trigPin = 2;
const int echoPin = 4;

// L298N motor driver pins
const int ENA = 5;  // left motor speed (PWM)
const int IN1 = 6;  // left motor direction
const int IN2 = 7;  // left motor direction
const int IN3 = 8;  // right motor direction
const int IN4 = 9;  // right motor direction
const int ENB = 10; // right motor speed (PWM)

const int obstacleDistanceCm = 20; // stop and turn if something is closer than this
const int driveSpeed = 180;        // 0-255

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENB, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  long distanceCm = readDistanceCm();

  Serial.print("Distance: ");
  Serial.print(distanceCm);
  Serial.println(" cm");

  if (distanceCm > 0 && distanceCm < obstacleDistanceCm) {
    // Obstacle ahead! Stop, back up, and turn.
    stopMotors();
    delay(200);
    moveBackward(driveSpeed);
    delay(400);
    turnRight(driveSpeed);
    delay(400);
    stopMotors();
    delay(100);
  } else {
    moveForward(driveSpeed);
  }
}

long readDistanceCm() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long durationMicros = pulseIn(echoPin, HIGH, 30000); // 30ms timeout ~ 5m max range

  if (durationMicros == 0) {
    return -1; // no echo heard (too far / nothing there)
  }

  long distanceCm = durationMicros * 0.0343 / 2;
  return distanceCm;
}

void moveForward(int speed) {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, speed);
  analogWrite(ENB, speed);
}

void moveBackward(int speed) {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENA, speed);
  analogWrite(ENB, speed);
}

void turnRight(int speed) {
  // Left wheel forward, right wheel backward -> spins right
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENA, speed);
  analogWrite(ENB, speed);
}

void stopMotors() {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
}
