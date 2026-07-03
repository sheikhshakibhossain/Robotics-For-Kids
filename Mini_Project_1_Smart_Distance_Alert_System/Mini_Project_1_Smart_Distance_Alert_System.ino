// Smart Distance Alert System
// Ultrasonic sensor measures distance -> LED + Buzzer warn us when something is too close!

const int trigPin = 9;
const int echoPin = 10;
const int ledPin = 7;
const int buzzerPin = 8;

const int alertDistanceCm = 15; // how close is "too close" (in centimeters)

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(ledPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  long distanceCm = readDistanceCm();

  Serial.print("Distance: ");
  Serial.print(distanceCm);
  Serial.println(" cm");

  if (distanceCm > 0 && distanceCm < alertDistanceCm) {
    // Too close! Turn on the warning.
    digitalWrite(ledPin, HIGH);
    tone(buzzerPin, 1000);
  } else {
    // All clear.
    digitalWrite(ledPin, LOW);
    noTone(buzzerPin);
  }

  delay(200);
}

long readDistanceCm() {
  // Send a short ultrasonic "shout"
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Listen for the "echo" to come back
  long durationMicros = pulseIn(echoPin, HIGH, 30000); // 30ms timeout ~ 5m max range

  if (durationMicros == 0) {
    return -1; // no echo heard (too far / nothing there)
  }

  // Speed of sound ~ 0.0343 cm/microsecond, divide by 2 (there and back)
  long distanceCm = durationMicros * 0.0343 / 2;
  return distanceCm;
}
