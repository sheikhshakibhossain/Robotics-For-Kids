# 🤖 Main Project: Smart Obstacle Avoiding Robot

This is the big one! We're combining everything from Mini Projects 1 & 2 — plus motors and wheels — to build a robot that drives around a room all by itself, using its "bat sense" to steer away from walls and furniture before it crashes.

### 🌟 What we're building

![Finished project example](images/finished_project_example.jpg)

*Example build: a 2WD robot chassis with an ultrasonic sensor "face" mounted at the front, an Arduino brain on top, and a motor driver underneath. ([source](https://www.instructables.com/Obstacle-Avoiding-Robot-Car-Using-Arduino/))*

## 🧰 What you need

| Component | What it does | Picture |
|---|---|---|
| Arduino Nano | The "brain" that runs our code | ![Arduino Nano](images/arduino_nano.jpg) |
| HC-SR04 Ultrasonic Sensor | The robot's "eyes" — detects obstacles ahead | ![HC-SR04](images/hc-sr04_ultrasonic_sensor.jpg) |
| L298N Motor Driver | Lets the tiny Arduino control two much more powerful motors | ![L298N](images/l298n_motor_driver.jpg) |
| 2× DC Gear Motor + Wheel | Drive the robot forward, backward, and let it turn | ![DC Gear Motor](images/dc_gear_motor.jpg) |
| 2WD Robot Chassis | The "body" that holds everything together | ![Robot Chassis](images/robot_chassis.jpg) |
| Battery Pack (4×AA or similar) | Powers the motors so the robot can drive untethered | ![Battery Pack](images/battery_holder.jpg) |
| Jumper wires | Connect everything together | — |

## 🔌 How to wire it up

![Circuit diagram](images/circuit_diagram.jpg)

| Component pin | Connects to Arduino pin |
|---|---|
| HC-SR04 `VCC` | 5V |
| HC-SR04 `GND` | GND |
| HC-SR04 `Trig` | Pin 2 |
| HC-SR04 `Echo` | Pin 4 |
| L298N `ENA` (left motor speed) | Pin 5 |
| L298N `IN1` (left motor direction) | Pin 6 |
| L298N `IN2` (left motor direction) | Pin 7 |
| L298N `IN3` (right motor direction) | Pin 8 |
| L298N `IN4` (right motor direction) | Pin 9 |
| L298N `ENB` (right motor speed) | Pin 10 |
| L298N `GND` | Arduino GND (must share a common ground!) |
| Battery pack `+` / `−` | L298N power input terminal |
| Left motor wires | L298N `OUT1` / `OUT2` |
| Right motor wires | L298N `OUT3` / `OUT4` |

> ⚠️ The Arduino and the L298N must share a common ground (`GND` wire between them) even though the motors get their power from the separate battery pack — otherwise the signals won't make sense to the motor driver.

## 🧠 How it works

1. Just like Mini Projects 1 & 2, the ultrasonic sensor keeps measuring the distance to whatever is in front of the robot.
2. The L298N motor driver acts like a translator: the Arduino sends it small, safe signals (`HIGH`/`LOW` for direction, a PWM signal for speed), and the L298N uses the battery's power to actually spin the two motors.
3. **AI-based decision making**: while the path ahead is clear, the robot drives forward. The moment the sensor sees something closer than 20 cm, the robot:
   - Stops
   - Backs up a little
   - Turns right
   - Checks again, and keeps exploring!

That "sense → decide → act" loop is the same basic pattern used in real self-driving robots and cars.

## 💻 The code

Open [`7_main_project_Smart_Obstacle_Avoiding_Robot.ino`](7_main_project_Smart_Obstacle_Avoiding_Robot.ino) in the Arduino IDE, or copy it from here:

```cpp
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
```

## 🚀 Try it yourself!

- Change `obstacleDistanceCm` to make the robot more cautious (bigger number) or more daring (smaller number).
- Change `driveSpeed` (0-255) to make the robot faster or slower.
- Challenge: instead of always turning right, make it pick a random direction with `random(0, 2)`.
- Challenge: add a second ultrasonic sensor facing sideways so the robot can tell *which way* is clearer before it turns.

## 📷 Photo credits

Component photos: [Arduino Nano](https://commons.wikimedia.org/wiki/File:Arduino_Nano.jpg) (David Mellis, Wikimedia Commons, CC BY 2.0), [HC-SR04 sensor](https://commons.wikimedia.org/wiki/File:HC_SR04_Ultrasonic_sensor_1480322_3_4_HDR_Enhancer.jpg) (Nevit Dilmen, Wikimedia Commons, CC BY-SA 3.0), [L298N Motor Driver](https://www.sparkfun.com/sparkfun-full-bridge-motor-driver-breakout-l298n.html) (SparkFun Electronics), [DC Gear Motor](https://www.adafruit.com/product/3777) (Adafruit Industries), [2WD Robot Chassis](https://www.adafruit.com/product/2939) (Adafruit Industries), [Battery Holder](https://www.sparkfun.com/battery-holder-4xaa-with-cover-and-switch.html) (SparkFun Electronics) — vendor product photos, used here for educational reference.

Finished-build inspiration photo from [Instructables: Obstacle Avoiding Robot Car Using Arduino](https://www.instructables.com/Obstacle-Avoiding-Robot-Car-Using-Arduino/) — © original author, used here for educational reference.

Circuit diagram created for this course (component photos as credited above).
