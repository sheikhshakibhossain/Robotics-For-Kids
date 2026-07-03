// Smart Blind Stick
// Ultrasonic sensor "feels" for obstacles ahead -> buzzer beeps faster the closer they are!

const int trigPin = 9;
const int echoPin = 10;
const int buzzerPin = 8;

const int dangerDistanceCm = 10; // very close: fast beeping
const int warningDistanceCm = 30; // getting close: slow beeping

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(buzzerPin, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  long distanceCm = readDistanceCm();

  Serial.print("Distance: ");
  Serial.print(distanceCm);
  Serial.println(" cm");

  if (distanceCm > 0 && distanceCm < dangerDistanceCm) {
    beep(80); // fast beeps: obstacle very close
  } else if (distanceCm > 0 && distanceCm < warningDistanceCm) {
    beep(300); // slower beeps: obstacle nearby
  } else {
    noTone(buzzerPin); // path is clear, stay quiet
  }
}

void beep(int gapMillis) {
  tone(buzzerPin, 1500);
  delay(gapMillis);
  noTone(buzzerPin);
  delay(gapMillis);
}

long readDistanceCm() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long durationMicros = pulseIn(echoPin, HIGH, 30000); // 30ms timeout ~ 5m max range

  if (durationMicros == 0) {
    return -1; // no echo heard
  }

  long distanceCm = durationMicros * 0.0343 / 2;
  return distanceCm;
}
