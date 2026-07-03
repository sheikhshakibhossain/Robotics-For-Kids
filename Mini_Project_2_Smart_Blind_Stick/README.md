# 🦯 Mini Project 2: Smart Blind Stick

**Problem:** Visually impaired people can't always see obstacles in their path.

**Solution:** We attach an ultrasonic "bat sense" sensor to a walking stick. It listens for objects ahead and beeps faster and faster the closer they get — like a parking sensor in a car, but for walking!

### 🌟 What we're building

![Finished project example](images/finished_project_example.jpg)

*Example build: a DIY smart blind stick with an Arduino + ultrasonic sensor mounted on a cane. ([source](https://circuitdigest.com/microcontroller-projects/how-to-build-a-smart-blind-stick-using-arduino-nano-and-ultrasonic-sensor))*

## 🧰 What you need

| Component | What it does | Picture |
|---|---|---|
| Arduino Nano | The "brain" that runs our code | ![Arduino Nano](images/arduino_nano.jpg) |
| HC-SR04 Ultrasonic Sensor | Detects obstacles ahead by bouncing sound off them | ![HC-SR04](images/hc-sr04_ultrasonic_sensor.jpg) |
| Buzzer *(or a vibration motor if you want silent alerts)* | Warns the user with sound (or a buzz they can feel) | ![Buzzer](images/buzzer.jpg) |
| Battery pack | Powers the stick so it's not plugged into a computer | — |
| A stick, cane, or cardboard tube | The "body" everything gets taped/mounted to | — |

> 💡 Swap-in tip: if you use a vibration motor instead of a buzzer, wire it the same way (`+` to pin 8, `−` to GND) — the code below works for either one.

## 🔌 How to wire it up

![Circuit diagram](images/circuit_diagram.jpg)

| Component pin | Connects to Arduino pin |
|---|---|
| HC-SR04 `VCC` | 5V |
| HC-SR04 `GND` | GND |
| HC-SR04 `Trig` | Pin 9 |
| HC-SR04 `Echo` | Pin 10 |
| Buzzer/vibration motor `+` | Pin 8 |
| Buzzer/vibration motor `−` | GND |

Mount the sensor near the top of the stick, pointing forward, so it "looks" where the person is walking.

## 🧠 How it works

1. The sensor pings sound waves forward and times how long the echo takes to bounce back.
2. That time is converted into a distance, in centimeters — just like Mini Project 1!
3. **AI-based decision logic**: the closer the obstacle, the more urgent the beep:
   - Under 10 cm → fast beeping (danger, stop!)
   - Under 30 cm → slower beeping (something's ahead, be careful)
   - Clear path → silence

## 💻 The code

Open [`Mini_Project_2_Smart_Blind_Stick.ino`](Mini_Project_2_Smart_Blind_Stick.ino) in the Arduino IDE, or copy it from here:

```cpp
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
```

## 🚀 Try it yourself!

- Change `dangerDistanceCm` and `warningDistanceCm` to make the stick more or less sensitive.
- Challenge: instead of a buzzer, wire in a vibration motor so the alert is silent (great for a real assistive device!).
- Challenge: add a second sensor pointing down to detect steps or holes in the ground.

## 📷 Photo credits

Component photos from Wikimedia Commons: [Arduino Nano](https://commons.wikimedia.org/wiki/File:Arduino_Nano.jpg) (David Mellis, CC BY 2.0), [HC-SR04 sensor](https://commons.wikimedia.org/wiki/File:HC_SR04_Ultrasonic_sensor_1480322_3_4_HDR_Enhancer.jpg) (Nevit Dilmen, CC BY-SA 3.0), [Piezo buzzer](https://commons.wikimedia.org/wiki/File:Ideenwelt_EM2862_-_Piezoelectric_buzzer-91799.jpg) (Raimond Spekking, CC BY-SA 4.0).

Finished-build inspiration photo from [CircuitDigest: How to Build a Smart Blind Stick using Arduino Nano and Ultrasonic Sensor](https://circuitdigest.com/microcontroller-projects/how-to-build-a-smart-blind-stick-using-arduino-nano-and-ultrasonic-sensor) — © original author, used here for educational reference.

Circuit diagram created for this course (component photos as credited above).

> Want to know *how* the buzzer actually works (piezoelectric vibration)? See [Class 1](../Class_1_Smart_Robotics_AI_Fundamentals) for the component deep-dive with animations.
