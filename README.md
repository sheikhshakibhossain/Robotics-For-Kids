# Robotics-For-Kids

Arduino IDE sketches for the Space Innovation Camp Academy Robotics & AI Course (2nd Semester).

**What:** An 8-class course (2 months, 4 hrs/class) where kids build up from a single sensor reading to a fully autonomous robot — 2 mini projects along the way, then one main project that combines everything.

**Why:** Robots need to sense the world before they can safely act in it — the same "sense → think → act" loop used in real self-driving cars and Mars rovers. Kids learn this by feeling the problem first (how do I know something is too close?) before being handed the solution.

**Solution:** Each class adds exactly one new building block — a sensor, an actuator, a motor, a decision loop — until Class 7's Main Project (Smart Obstacle Avoiding Robot) strings them all together into one autonomous build, tested and raced in Class 8's competition.

## What kids get out of this course

- **Real hardware skills** — wiring sensors, actuators, and motor drivers; reading datasheets; debugging a circuit that doesn't work yet.
- **Real programming skills** — Arduino/C++ fundamentals, functions, state machines, and reading sensor data instead of just following a tutorial.
- **AI & engineering thinking** — the sense → think → act loop behind real robots and self-driving cars, plus the Ask → Imagine → Plan → Create → Test design process professionals actually use.
- **Problem-first learning** — every concept is introduced through a real problem (e.g. "how do I know something is too close?") before the solution, so kids understand *why*, not just *how*.
- **Confidence from finishing things** — 2 mini projects, 1 main project, and a working robot to show off, not just slides or worksheets.
- **Portfolio-worthy outcomes** — a certificate of completion and a robot that competes in a live showcase.

## Class-by-class index

- [1_class_Smart_Robotics_AI_Fundamentals](1_class_Smart_Robotics_AI_Fundamentals) — sensors/actuators/AI vocab, engineering design process, first ultrasonic sensor reading
- [2_class_Understanding_Distance_Detection](2_class_Understanding_Distance_Detection) — ultrasonic sensor deep-dive, distance math, object detection principles
- [3_mini_project_Smart_Distance_Alert_System](3_mini_project_Smart_Distance_Alert_System) — Mini Project 1
- [4_class_Motion_Motor_Control](4_class_Motion_Motor_Control) — DC motors, L298N motor driver, H-bridge, PWM speed control
- [5_mini_project_Smart_Blind_Stick](5_mini_project_Smart_Blind_Stick) — Mini Project 2
- [6_class_Robot_Intelligence_Navigation](6_class_Robot_Intelligence_Navigation) — sense-think-act loop, obstacle detection strategies, state machines
- [7_main_project_Smart_Obstacle_Avoiding_Robot](7_main_project_Smart_Obstacle_Avoiding_Robot) — Main Project
- [8_class_Testing_Competition_Showcase](8_class_Testing_Competition_Showcase) — optimization tips, troubleshooting checklist, self-test code, presentation tips

Each folder name is prefixed with its class number in the 8-class course.

Project folders (`mini_project` / `main_project`) are self-contained Arduino sketches — folder name matches the `.ino` file, as required by the Arduino IDE. Class folders have no separate sketch; their demo code lives inline in the README (copy-paste into the Arduino IDE).
