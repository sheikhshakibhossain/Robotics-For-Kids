# ⚙️ Class 4: Motion & Motor Control

Our robot can already "sense" (Classes 1-2) and "alert" (Mini Projects 1 & 2). Today we give it the ability to **move** — real wheels, real motors, real power.

## 🧰 What you need

| Component | What it does | Picture |
|---|---|---|
| Arduino Nano | The "brain" that runs our code | ![Arduino Nano](images/arduino_nano.jpg) |
| DC Gear Motor + Wheel | Spins to drive the robot forward, backward, or turn | ![DC Gear Motor](images/dc_gear_motor.jpg) |
| L298N Motor Driver | Lets the tiny Arduino safely control two powerful motors | ![L298N](images/l298n_motor_driver.jpg) |
| Battery Pack | Powers the motors (motors need way more current than the Arduino can supply!) | ![Battery Pack](images/battery_holder.jpg) |
| 2WD Robot Chassis | The frame that holds the motors, wheels, and electronics | ![Robot Chassis](images/robot_chassis.jpg) |

## ⚡ How a DC motor works

**What:** A DC (Direct Current) motor turns electricity into spinning motion using magnets.

**When:** Anywhere something needs to physically move or spin — wheels, fans, propellers.

**How it works:**

![DC motor working animation](images/dc_motor_working.gif)

1. Electric current flows through a coil of wire (the armature) sitting between two magnets (**N**orth and **S**outh).
2. A current-carrying wire inside a magnetic field feels a *push* (this is the same force that makes speakers vibrate!).
3. That push spins the armature.
4. A clever little switch called a **commutator** flips the current's direction every half-turn, so the push keeps happening in the same rotational direction instead of stalling.

The more voltage (and current) you give it, the faster/harder it spins — but a motor needs much more current than an Arduino pin can safely provide, which is exactly why we need our next component...

## 🔀 The L298N Motor Driver (and the H-Bridge inside it)

**What:** A little board that sits *between* the Arduino and the motors. The Arduino tells it what to do using tiny, safe signals; the L298N uses the battery's power to actually drive the motors.

**When:** Any time you want a microcontroller to control a motor, since microcontroller pins can't supply enough current on their own.

**How it works — the H-Bridge:**

![H-Bridge direction animation](images/hbridge_direction.gif)

Inside the L298N is a circuit called an **H-Bridge** — four switches arranged in the shape of an "H" with the motor in the middle.

- Close switches **S1 + S4** → current flows one way through the motor → spins **forward**.
- Close switches **S2 + S3** instead → current flows the *opposite* way → spins **reverse**.
- Never close S1+S2 or S3+S4 together — that would short-circuit the battery!

On the L298N board, you don't touch these switches directly — you just set `IN1`/`IN2` (for motor A) or `IN3`/`IN4` (for motor B) HIGH or LOW, and the board's internal transistors do the switching for you. A separate `ENA`/`ENB` pin controls *speed* using PWM (rapidly turning the power on/off — the faster the on/off blinking, the faster the average speed).

## 🔌 How to wire it up

![Circuit diagram](images/circuit_diagram.jpg)

| Component pin | Connects to Arduino pin |
|---|---|
| L298N `ENA` (left motor speed) | Pin 5 |
| L298N `IN1` (left motor direction) | Pin 6 |
| L298N `IN2` (left motor direction) | Pin 7 |
| L298N `IN3` (right motor direction) | Pin 8 |
| L298N `IN4` (right motor direction) | Pin 9 |
| L298N `ENB` (right motor speed) | Pin 10 |
| L298N `GND` | Arduino GND (common ground!) |
| Battery pack `+`/`−` | L298N power input terminal |
| Left motor wires | L298N `OUT1`/`OUT2` |
| Right motor wires | L298N `OUT3`/`OUT4` |

## 💻 Demo code: Activity — Build and Test Rover Chassis

This demo drives both motors forward for 2 seconds, backward for 2 seconds, then does a speed ramp-up so you can feel PWM speed control in action.

```cpp
// Class 4 Demo: Motor Control Basics
// Drives forward, backward, and ramps speed up/down using PWM.

const int ENA = 5;
const int IN1 = 6;
const int IN2 = 7;
const int IN3 = 8;
const int IN4 = 9;
const int ENB = 10;

void setup() {
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENB, OUTPUT);
}

void loop() {
  // Drive forward at full speed for 2 seconds
  setDirection(true);
  analogWrite(ENA, 200);
  analogWrite(ENB, 200);
  delay(2000);

  stopMotors();
  delay(500);

  // Drive backward for 2 seconds
  setDirection(false);
  analogWrite(ENA, 200);
  analogWrite(ENB, 200);
  delay(2000);

  stopMotors();
  delay(500);

  // Ramp speed up from 0 to 255 (feel it get faster!)
  setDirection(true);
  for (int speed = 0; speed <= 255; speed += 5) {
    analogWrite(ENA, speed);
    analogWrite(ENB, speed);
    delay(50);
  }

  stopMotors();
  delay(1000);
}

void setDirection(bool forward) {
  digitalWrite(IN1, forward ? HIGH : LOW);
  digitalWrite(IN2, forward ? LOW : HIGH);
  digitalWrite(IN3, forward ? HIGH : LOW);
  digitalWrite(IN4, forward ? LOW : HIGH);
}

void stopMotors() {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
}
```


## 🚙 🎮 2 wheel basic Car Control
```cpp
// Serial Controlled L298N Robot
// Arduino Nano

const int ENA = 5;
const int IN1 = 6;
const int IN2 = 7;
const int IN3 = 8;
const int IN4 = 9;
const int ENB = 10;

int speedValue = 200;

void setup() {
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENB, OUTPUT);

  Serial.begin(9600);

  stopMotors();
  printHelp();
}

void loop() {

  if (Serial.available()) {

    char cmd = tolower(Serial.read());

    switch (cmd) {

      case 'w':
        forward();
        Serial.println("Forward");
        break;

      case 's':
        backward();
        Serial.println("Backward");
        break;

      case 'a':
        left();
        Serial.println("Left");
        break;

      case 'd':
        right();
        Serial.println("Right");
        break;

      case 'x':
        stopMotors();
        Serial.println("Stop");
        break;

      case '+':
        speedValue += 10;
        if (speedValue > 255)
          speedValue = 255;

        applySpeed();

        Serial.print("Speed = ");
        Serial.println(speedValue);
        break;

      case '-':
        speedValue -= 10;
        if (speedValue < 0)
          speedValue = 0;

        applySpeed();

        Serial.print("Speed = ");
        Serial.println(speedValue);
        break;

      case 'h':
        printHelp();
        break;
    }
  }

  // Show help every 10 seconds
  static unsigned long lastHelp = 0;

  if (millis() - lastHelp > 10000) {
    printHelp();
    lastHelp = millis();
  }
}

void applySpeed() {
  analogWrite(ENA, speedValue);
  analogWrite(ENB, speedValue);
}

void forward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  applySpeed();
}

void backward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);

  applySpeed();
}

void left() {
  // Left motor backward
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  // Right motor forward
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  applySpeed();
}

void right() {
  // Left motor forward
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  // Right motor backward
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);

  applySpeed();
}

void stopMotors() {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
}

void printHelp() {

  Serial.println();
  Serial.println("===== L298N Motor Control =====");
  Serial.println("w : Forward");
  Serial.println("s : Backward");
  Serial.println("a : Left");
  Serial.println("d : Right");
  Serial.println("x : Stop");
  Serial.println("+ : Increase Speed");
  Serial.println("- : Decrease Speed");
  Serial.println("h : Show Help");
  Serial.print("Current Speed: ");
  Serial.println(speedValue);
  Serial.println("===============================");
  Serial.println();
}
```

## 🚀 Try it yourself!

- Change the ramp-up loop's `speed += 5` to `speed += 1` — notice it takes longer to reach full speed.
- Make only the left motor spin (set `ENB` to 0) — what happens to the robot? (Hint: this is how robots turn!)
- Challenge: write a `turnLeft()` function like the `setDirection()` function above, but spinning the two wheels in opposite directions.

## 📷 Photo & animation credits

Component photos: [Arduino Nano](https://commons.wikimedia.org/wiki/File:Arduino_Nano.jpg) (David Mellis, Wikimedia Commons, CC BY 2.0), [L298N Motor Driver](https://www.sparkfun.com/sparkfun-full-bridge-motor-driver-breakout-l298n.html) (SparkFun Electronics), [DC Gear Motor](https://www.adafruit.com/product/3777) (Adafruit Industries), [2WD Robot Chassis](https://www.adafruit.com/product/2939) (Adafruit Industries), [Battery Holder](https://www.sparkfun.com/battery-holder-4xaa-with-cover-and-switch.html) (SparkFun Electronics) — vendor product photos, used here for educational reference.

DC motor animation: [Electric motor.gif](https://commons.wikimedia.org/wiki/File:Electric_motor.gif) (Abnormaal, Wikimedia Commons, CC BY-SA 3.0).

H-Bridge direction diagram created for this course.

Circuit diagram created for this course (component photos as credited above).
