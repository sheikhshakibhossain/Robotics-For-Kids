# 🚨 Mini Project 1: Smart Distance Alert System

Ever seen a bat fly in the dark without bumping into anything? Bats "shout" sound waves and listen for the echo to know what's around them. That's exactly what we're building — a robot "bat sense" that shouts with sound and lights up an LED + beeps a buzzer when something gets too close!

### 🌟 What we're building

![Finished project example](images/finished_project_example.jpg)

*Example build: Arduino + ultrasonic sensor + LEDs + buzzer on a breadboard. ([source](https://www.instructables.com/Arduino-Distance-Detector-with-a-Buzzer-and-LEDs/))*

## 🧰 What you need

| Component | What it does | Picture |
|---|---|---|
| Arduino Nano | The "brain" that runs our code | ![Arduino Nano](images/arduino_nano.jpg) |
| HC-SR04 Ultrasonic Sensor | Sends sound waves and listens for the echo — just like a bat! | ![HC-SR04](images/hc-sr04_ultrasonic_sensor.jpg) |
| LED | Lights up when something is too close | ![LED](images/led.jpg) |
| Buzzer | Beeps a warning sound | ![Buzzer](images/buzzer.jpg) |
| Breadboard + jumper wires | Connect everything together | — |
| Resistor (220Ω) | Protects the LED from too much current | — |

## 🔌 How to wire it up

![Circuit diagram](images/circuit_diagram.jpg)

| Component pin | Connects to Arduino pin |
|---|---|
| HC-SR04 `VCC` | 5V |
| HC-SR04 `GND` | GND |
| HC-SR04 `Trig` | Pin 9 |
| HC-SR04 `Echo` | Pin 10 |
| LED long leg (+) → through 220Ω resistor | Pin 7 |
| LED short leg (−) | GND |
| Buzzer `+` | Pin 8 |
| Buzzer `−` | GND |

## 🧠 How it works

1. The sensor shouts a burst of ultrasonic sound (too high-pitched for us to hear).
2. It listens for the echo bouncing back off an object.
3. The Arduino times how long the echo took, and does some math to turn that into a distance in centimeters.
4. **Basic AI logic**: if the object is *closer than 15 cm* → turn on the LED and beep the buzzer. Otherwise → stay quiet. That "if too close, warn me" decision is a simple form of AI!

## 💻 The code

Open [`Mini_Project_1_Smart_Distance_Alert_System.ino`](Mini_Project_1_Smart_Distance_Alert_System.ino) in the Arduino IDE, or copy it from here:

```cpp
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
```

## 🚀 Try it yourself!

- Change `alertDistanceCm` to `30` — now it warns you from further away. Try `5` — now it only warns at the very last second!
- Open the **Serial Monitor** (Tools → Serial Monitor) to watch the live distance readings scroll by.
- Challenge: make the LED blink faster the closer the object gets, instead of just turning on.

## 📷 Photo credits

Component photos from Wikimedia Commons: [Arduino Nano](https://commons.wikimedia.org/wiki/File:Arduino_Nano.jpg) (David Mellis, CC BY 2.0), [HC-SR04 sensor](https://commons.wikimedia.org/wiki/File:HC_SR04_Ultrasonic_sensor_1480322_3_4_HDR_Enhancer.jpg) (Nevit Dilmen, CC BY-SA 3.0), [5mm Red LED](https://commons.wikimedia.org/wiki/File:5mm_Red_LED.jpg) (CC BY-SA 2.0), [Piezo buzzer](https://commons.wikimedia.org/wiki/File:Ideenwelt_EM2862_-_Piezoelectric_buzzer-91799.jpg) (Raimond Spekking, CC BY-SA 4.0).

Finished-build inspiration photo from [Instructables: Arduino Distance Detector With a Buzzer and LED's](https://www.instructables.com/Arduino-Distance-Detector-with-a-Buzzer-and-LEDs/) — © original author, used here for educational reference.

Circuit diagram created for this course (component photos as credited above).

> Want to know *how* the LED and buzzer actually work (electroluminescence, piezoelectric vibration)? See [Class 1](../Class_1_Smart_Robotics_AI_Fundamentals) for the component deep-dive with animations.
