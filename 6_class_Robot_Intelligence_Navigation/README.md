# 🧭 Class 6: Robot Intelligence & Navigation

We now have sensing (Classes 1-2), alerting (Mini Projects 1-2), and moving (Class 4). Today we connect the dots: how does a robot actually *decide* what to do, moment to moment? This class is 100% about the **logic**, no new hardware — everything below builds on components you already have.

## 🔁 The Sense → Think → Act loop

Every autonomous robot — from a robot vacuum to a Mars rover — runs the exact same loop, over and over, many times per second:

![Sense Think Act loop](images/sense_think_act.gif)

- **Sense**: Read the sensor (our HC-SR04 ultrasonic distance).
- **Think**: Decide what that reading means (if/else logic — "is it too close?").
- **Act**: Command the actuators (motors, LEDs, buzzers) based on that decision.

Then the loop repeats — sense again, think again, act again — forever, which is exactly what `loop()` does in Arduino!

## 🌳 Obstacle Detection Strategies

There's more than one way to "think" about a sensor reading. A few common strategies:

| Strategy | How it works | Trade-off |
|---|---|---|
| **Single threshold** | If distance < X, stop/turn | Simple, but reacts the same way to *any* obstacle |
| **Multiple zones** | Different behavior for "danger," "caution," "clear" | More nuanced, still simple to code (used in Mini Project 2!) |
| **State machine** | The robot remembers *what it's currently doing* (driving, avoiding, turning) and only changes state when needed | Lets the robot finish an action (like a full turn) instead of getting "confused" mid-maneuver |

## 💻 Demo code: Activity — Program Robot Behaviors

This demo shows a simple **state machine** — the core upgrade from the Main Project's basic if/else. Instead of just reacting instantly, the robot remembers which "state" it's in (`DRIVING`, `BACKING_UP`, or `TURNING`) and finishes each maneuver properly using non-blocking timing (`millis()`) instead of `delay()` — this is what real robot code looks like, since `delay()` freezes the whole program and stops it from re-checking sensors while backing up or turning.

```cpp
// Class 6 Demo: Robot Behavior State Machine
// Same sense-think-act loop as the Main Project, but using a proper state
// machine and millis() timing instead of delay() so the robot could, in
// theory, react to new sensor readings even mid-maneuver.

const int trigPin = 2;
const int echoPin = 4;

enum RobotState { DRIVING, BACKING_UP, TURNING };
RobotState state = DRIVING;
unsigned long stateStartTime = 0;

const int obstacleDistanceCm = 20;

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  Serial.begin(9600);
}

void loop() {
  long distanceCm = readDistanceCm();
  unsigned long elapsed = millis() - stateStartTime;

  switch (state) {
    case DRIVING:
      Serial.println("State: DRIVING (motors forward)");
      if (distanceCm > 0 && distanceCm < obstacleDistanceCm) {
        changeState(BACKING_UP);
      }
      break;

    case BACKING_UP:
      Serial.println("State: BACKING_UP (motors reverse)");
      if (elapsed > 400) {
        changeState(TURNING);
      }
      break;

    case TURNING:
      Serial.println("State: TURNING (spin right)");
      if (elapsed > 400) {
        changeState(DRIVING);
      }
      break;
  }

  delay(100); // just to keep Serial output readable for this demo
}

void changeState(RobotState newState) {
  state = newState;
  stateStartTime = millis();
}

long readDistanceCm() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long durationMicros = pulseIn(echoPin, HIGH, 30000);
  if (durationMicros == 0) return -1;

  return durationMicros * 0.0343 / 2;
}
```

**Wiring:** same HC-SR04 wiring as the Main Project (`Trig` → Pin 2, `Echo` → Pin 4) — see [Main Project circuit diagram](../7_main_project_Smart_Obstacle_Avoiding_Robot/images/circuit_diagram.jpg) if you want to wire this up on its own before combining it with motors.

| Component | Picture |
|---|---|
| Arduino Nano | ![Arduino Nano](images/arduino_nano.jpg) |
| HC-SR04 Ultrasonic Sensor | ![HC-SR04](images/hc-sr04_ultrasonic_sensor.jpg) |

## 🐞 Testing and Debugging tips

- **Print everything.** `Serial.println()` is your best friend — print the sensor reading *and* the current state every loop, so you can see exactly what the robot is "thinking."
- **Test one piece at a time.** Don't wire the motors and debug the sensor logic simultaneously — get the state machine printing the right states first (motors unplugged), then add motors.
- **Give it edge cases.** What happens if nothing is in front of the sensor at all (no echo)? Our code treats `-1` as "no obstacle," but make sure that's actually the behavior you want.

## 🚀 Try it yourself!

- Add a 4th state, `STUCK`, that triggers if the robot has tried backing up and turning 3 times in a row without finding a clear path.
- Change `TURNING` to randomly pick left or right instead of always turning the same way.

## 📷 Photo & animation credits

Component photos from Wikimedia Commons: [Arduino Nano](https://commons.wikimedia.org/wiki/File:Arduino_Nano.jpg) (David Mellis, CC BY 2.0), [HC-SR04 sensor](https://commons.wikimedia.org/wiki/File:HC_SR04_Ultrasonic_sensor_1480322_3_4_HDR_Enhancer.jpg) (Nevit Dilmen, CC BY-SA 3.0).

Sense-Think-Act loop diagram created for this course.
