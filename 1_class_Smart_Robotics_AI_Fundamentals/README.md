# 🧠 Class 1: Smart Robotics & AI Fundamentals

Welcome to robotics! Before we build anything big, let's learn the vocabulary every robot builder needs — and take our very first "sense" reading with a real sensor.

## 🤖 What makes something a "robot"?

Every robot — from a toy car to a Mars rover — is built from the same three ingredients:

| Part | What it means | Example in our kit |
|---|---|---|
| **Sensor** | How a robot *feels* or *sees* the world | The ultrasonic sensor "feels" distance |
| **Actuator** | How a robot *does* something / moves | A motor, an LED, or a buzzer |
| **Brain (AI logic)** | How a robot *decides* what to do with what it senses | The Arduino, running our code |

That's it! Every project this semester is just a different combination of these three things.

## 🛠️ The Engineering Design Process

Real engineers don't just start building — they follow a loop:

**Ask → Imagine → Plan → Create → Test → (improve and repeat!)**

- **Ask**: What problem are we solving? ("How do I know something is too close?")
- **Imagine**: What ideas could solve it?
- **Plan**: Sketch the circuit, choose the parts.
- **Create**: Build it!
- **Test**: Does it actually work? If not, go back and improve.

We'll use this exact loop for every mini project and the main project.

## 🦇 Meet our first sensor: HC-SR04 Ultrasonic Sensor

| Component | What it does | Picture |
|---|---|---|
| Arduino Nano | The "brain" that runs our code | ![Arduino Nano](images/arduino_nano.jpg) |
| HC-SR04 Ultrasonic Sensor | Our robot's first sense — hearing distance | ![HC-SR04](images/hc-sr04_ultrasonic_sensor.jpg) |

**What:** A small module with two "eyes" — one speaker (transmitter) and one microphone (receiver) — that measures distance using sound.

**When:** Whenever a robot needs to know "is something in front of me, and how far away?" — obstacle avoidance, parking sensors, blind sticks, water level sensors, and more.

**How it works:**

![Ultrasonic sensor working principle](images/ultrasonic_working.gif)

1. The Arduino sends a short pulse to the `Trig` (trigger) pin.
2. The sensor "shouts" a burst of ultrasonic sound (40,000 vibrations per second — too high-pitched for human ears).
3. The sound travels forward, hits an object, and bounces back as an echo.
4. The sensor raises its `Echo` pin HIGH the moment it shouts, and drops it LOW the moment the echo comes back.
5. The *time* the `Echo` pin stayed HIGH tells us how long the round trip took — and time + the speed of sound = distance!

We'll do the full distance math in Class 2. For now, let's just see the raw timing in action.

## 💡🔊 Meet our first actuators: LED & Buzzer

A sensor lets a robot *feel* the world — an **actuator** is how it *responds*. Our two simplest actuators are a light and a sound.

| Component | What it does | Picture |
|---|---|---|
| LED | Lights up to give a visual signal | ![LED](images/led.jpg) |
| Buzzer | Beeps to give an audible signal | ![Buzzer](images/buzzer.jpg) |

**LED — What:** A Light Emitting Diode — a diode that glows when current flows through it *the correct way*.

**LED — When:** Any time a robot needs a simple visual signal — a warning light, a status indicator, a "power on" light.

**LED — How it works:**

![LED working animation](images/led_working.gif)

An LED is a **diode**, which means it only lets current flow in one direction — long leg (+) to short leg (−). Wire it backwards and no current flows, so it stays dark, no matter how long you wait. When current *does* flow the right way, electrons crossing the LED's internal junction release their extra energy as light instead of heat.

**Buzzer — What:** A piezo buzzer — a small ceramic disc that vibrates to make sound when you apply voltage to it.

**Buzzer — When:** Any time a robot needs to make a sound — alarms, beeps, alerts, simple tunes.

**Buzzer — How it works:**

![Buzzer working animation](images/buzzer_working.gif)

The ceramic disc inside is "piezoelectric" — it physically bends when you put a voltage across it. Switching that voltage on and off thousands of times a second (which is exactly what Arduino's `tone()` function does) makes the disc flap that fast too, pushing air into sound waves we can hear.

We'll wire both of these up for real in Mini Project 1 (Class 3) — for now, just remember: **sensor sees, actuator responds.**

## 🔌 How to wire it up

![Circuit diagram](images/circuit_diagram.jpg)

| Component pin | Connects to Arduino pin |
|---|---|
| HC-SR04 `VCC` | 5V |
| HC-SR04 `GND` | GND |
| HC-SR04 `Trig` | Pin 9 |
| HC-SR04 `Echo` | Pin 10 |

## 💻 Demo code: Activity — Ultrasonic Sensor Experiments

This first demo doesn't calculate distance yet — it just proves the sensor is alive by printing the *raw echo time* to the Serial Monitor. Wave your hand closer and farther and watch the number change!

```cpp
// Class 1 Demo: Ultrasonic Sensor Experiments
// Prints the raw echo pulse duration (in microseconds) so we can see
// the sensor respond before we learn the distance math in Class 2.

const int trigPin = 9;
const int echoPin = 10;

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  Serial.begin(9600);
}

void loop() {
  // Send a short trigger pulse
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Measure how long the Echo pin stays HIGH
  long echoTimeMicros = pulseIn(echoPin, HIGH);

  Serial.print("Echo pulse length: ");
  Serial.print(echoTimeMicros);
  Serial.println(" microseconds");

  delay(300);
}
```

**Try it:** Open the Serial Monitor (Tools → Serial Monitor, set to 9600 baud). Put your hand close to the sensor, then move it away. Watch the number grow as your hand gets farther!

## 🚀 Try it yourself!

- What happens if you point the sensor at something soft, like a sweater? (Hint: soft materials absorb sound instead of bouncing it back.)
- What happens if you point it at a wall at a steep angle instead of straight on?

## 📷 Photo & animation credits

Component photos from Wikimedia Commons: [Arduino Nano](https://commons.wikimedia.org/wiki/File:Arduino_Nano.jpg) (David Mellis, CC BY 2.0), [HC-SR04 sensor](https://commons.wikimedia.org/wiki/File:HC_SR04_Ultrasonic_sensor_1480322_3_4_HDR_Enhancer.jpg) (Nevit Dilmen, CC BY-SA 3.0).

Working-principle animation from [YouTube: "Ultrasonic sensor working principle | How does HC-SR04 Work"](https://www.youtube.com/watch?v=vf2lW4LkmMQ), via Make a GIF — used here for educational reference.

Circuit diagram created for this course (component photos as credited above).
