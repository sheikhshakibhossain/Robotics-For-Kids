# 🏆 Class 8: Testing, Competition & Showcase

No new parts today — your robot is fully built! This class is about making it *reliable*, showing it off, and racing it in the final challenge.

![Finished robot](images/finished_project_example.jpg)

## 🔧 Robot Optimization

Small tweaks that make a big difference in the competition:

| Tune this | Why |
|---|---|
| `obstacleDistanceCm` | Too small → crashes. Too big → robot stops way too early and looks jumpy. |
| `driveSpeed` | Full speed (255) looks cool but overshoots turns. Try 150-200 for better control. |
| Backing-up / turning `delay()` time | If the robot doesn't turn far enough to clear an obstacle, increase the turn delay. If it spins too far, decrease it. |
| Wheel alignment | If the robot drifts to one side while "driving straight," one motor may be slightly faster — compensate with slightly different speeds per wheel. |

## 🩺 Troubleshooting Checklist

Work through these top-to-bottom whenever something's not working — most problems are caught in the first 3 steps!

| Symptom | Likely cause | Fix |
|---|---|---|
| Nothing happens at all | No power / bad USB cable | Check the battery pack is on and the USB cable is a data cable, not charge-only |
| Serial Monitor shows garbage text | Wrong baud rate | Make sure Serial Monitor baud rate matches `Serial.begin(9600)` in the code |
| Sensor always reads 0 or -1 | Wiring swapped, or common ground missing | Double-check `Trig`/`Echo` aren't swapped, and that sensor GND connects to Arduino GND |
| Motors don't spin at all | L298N not getting battery power, or GND not shared with Arduino | Check the battery pack terminals and confirm L298N `GND` ties back to Arduino `GND` |
| Only one motor spins | Loose wire on `OUT1-4`, or that `ENA`/`ENB` pin not set HIGH/PWM | Reseat the motor wires; check `analogWrite()` value isn't 0 |
| Robot spins in a circle instead of turning | `IN1`-`IN4` wiring reversed on one motor | Swap that motor's two wires, or swap its `IN` pins in code |
| Robot ignores close objects | Threshold too small, or sensor pointed too high/low | Lower `obstacleDistanceCm`; angle the sensor so it's level with likely obstacles |
| Code won't upload | Wrong board/port selected in Arduino IDE | Tools → Board → "Arduino Nano"; Tools → Port → select the right one; some Nano clones need Tools → Processor → "ATmega328P (Old Bootloader)" |

## 💻 Demo code: Component Self-Test

Before the competition, run this quick self-test to confirm every part still works — it exercises the sensor and both motors one at a time, printing results to Serial so you can catch a loose wire before you're on the starting line.

```cpp
// Class 8 Demo: Component Self-Test
// Run this before competition day to confirm the sensor and both motors
// are still working, one piece at a time.

const int trigPin = 2;
const int echoPin = 4;

const int ENA = 5;
const int IN1 = 6;
const int IN2 = 7;
const int IN3 = 8;
const int IN4 = 9;
const int ENB = 10;

void setup() {
  Serial.begin(9600);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENB, OUTPUT);

  Serial.println("=== SELF-TEST START ===");

  testSensor();
  testMotor("LEFT", IN1, IN2, ENA);
  testMotor("RIGHT", IN3, IN4, ENB);

  Serial.println("=== SELF-TEST COMPLETE ===");
}

void loop() {
  // Nothing here — self-test only runs once in setup().
}

void testSensor() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long durationMicros = pulseIn(echoPin, HIGH, 30000);

  Serial.print("[SENSOR] ");
  if (durationMicros == 0) {
    Serial.println("FAIL — no echo received. Check wiring!");
  } else {
    float distanceCm = durationMicros * 0.0343 / 2;
    Serial.print("OK — distance reads ");
    Serial.print(distanceCm);
    Serial.println(" cm");
  }
}

void testMotor(const char* name, int in1, int in2, int enPin) {
  Serial.print("[MOTOR ");
  Serial.print(name);
  Serial.println("] Spinning forward for 1 second...");

  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  analogWrite(enPin, 180);
  delay(1000);

  analogWrite(enPin, 0);
  Serial.print("[MOTOR ");
  Serial.print(name);
  Serial.println("] Done. Did it spin? Check by eye!");
  delay(500);
}
```

**How to use it:** Upload, then watch it run through the sensor and both motors automatically, and read the Serial Monitor to see which parts reported OK. If a motor test runs but the wheel didn't actually spin, that's your cue to check that motor's wiring even though the code "succeeded."

## 🎤 Project Presentation Tips

- **Explain the "why" before the "what."** Start with the problem (e.g., "visually impaired people can't always detect obstacles") before diving into how the circuit works.
- **Show, don't just tell.** Actually run the robot live — judges and classmates remember demonstrations more than slides.
- **Know your numbers.** Be ready to explain your `obstacleDistanceCm` and `driveSpeed` choices — "why 20cm and not 5cm?" is a great question to already have an answer for.

## 🏁 Final Challenge: Smart Obstacle Avoiding Robot Competition

Typical scoring ideas for the showcase competition:
- **Speed**: fastest time to cross a course without touching obstacles.
- **Reliability**: fewest collisions across multiple runs.
- **Design**: cleanest wiring, most creative chassis decoration.

Good luck — you built this whole thing yourself, from a single sensor reading in Class 1 to a fully autonomous robot!
