# 📏 Class 2: Understanding Distance & Detection

In Class 1 we saw the ultrasonic sensor respond with raw timing numbers. Today we turn that timing into an actual distance in centimeters — and build a real distance measurement system.

## 🔁 Quick recap

| Component | What it does | Picture |
|---|---|---|
| Arduino Nano | The "brain" that runs our code | ![Arduino Nano](images/arduino_nano.jpg) |
| HC-SR04 Ultrasonic Sensor | Sends sound waves and listens for the echo | ![HC-SR04](images/hc-sr04_ultrasonic_sensor.jpg) |

![Ultrasonic sensor working principle](images/ultrasonic_working.gif)

## 🧮 Turning time into distance

Sound travels at about **343 meters per second** in air — that's about **0.0343 centimeters per microsecond**. Since the `Echo` pin measures the *round trip* (there AND back), the formula is:

```
distance (cm) = (echo time in microseconds × 0.0343) / 2
```

We divide by 2 because the sound had to travel to the object *and* all the way back — we only want the one-way distance.

### 🎯 Object Detection Principles

Not every surface reflects sound equally well:

- **Hard, flat surfaces** (walls, doors, cardboard) → great reflections, accurate readings.
- **Soft, fuzzy surfaces** (sweaters, curtains, pillows) → absorb sound, weak or missing echo.
- **Angled surfaces** → sound bounces off at an angle, like light off a mirror, and might miss the sensor entirely, giving a "no echo" reading.

That's why real robots often sweep their sensor left-to-right, or use multiple sensors, to avoid missing angled obstacles.

## 🔌 How to wire it up

![Circuit diagram](images/circuit_diagram.jpg)

| Component pin | Connects to Arduino pin |
|---|---|
| HC-SR04 `VCC` | 5V |
| HC-SR04 `GND` | GND |
| HC-SR04 `Trig` | Pin 9 |
| HC-SR04 `Echo` | Pin 10 |

## 💻 Demo code: Activity — Build Distance Measurement System

```cpp
// Class 2 Demo: Distance Measurement System
// Converts the raw echo pulse time into a real distance in cm and inches.

const int trigPin = 9;
const int echoPin = 10;

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  Serial.begin(9600);
}

void loop() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long echoTimeMicros = pulseIn(echoPin, HIGH, 30000); // 30ms timeout ~ 5m max range

  if (echoTimeMicros == 0) {
    Serial.println("No echo heard — object too far or absorbed the sound.");
    return;
  }

  float distanceCm = echoTimeMicros * 0.0343 / 2;
  float distanceInches = distanceCm / 2.54;

  Serial.print("Distance: ");
  Serial.print(distanceCm);
  Serial.print(" cm  (");
  Serial.print(distanceInches);
  Serial.println(" inches)");

  delay(300);
}
```

## 🚀 Try it yourself!

- Measure the same object 5 times in a row — do you always get the *exact* same number, or does it wiggle a little? (Real sensors always have a bit of noise!)
- Try the "angled surface" experiment from above — point the sensor at a book held at a steep angle and see if the reading becomes unreliable.
- Challenge: modify the code to print `"TOO CLOSE!"` whenever the distance drops under 10 cm — this is the exact logic we'll use to build Mini Project 1 next class.

## 📷 Photo & animation credits

Component photos from Wikimedia Commons: [Arduino Nano](https://commons.wikimedia.org/wiki/File:Arduino_Nano.jpg) (David Mellis, CC BY 2.0), [HC-SR04 sensor](https://commons.wikimedia.org/wiki/File:HC_SR04_Ultrasonic_sensor_1480322_3_4_HDR_Enhancer.jpg) (Nevit Dilmen, CC BY-SA 3.0).

Working-principle animation from [YouTube: "Ultrasonic sensor working principle | How does HC-SR04 Work"](https://www.youtube.com/watch?v=vf2lW4LkmMQ), via Make a GIF — used here for educational reference.

Circuit diagram created for this course (component photos as credited above).
