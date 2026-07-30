# 🚀 Air Defense System Simulation

A real-time **Air Defense System Simulation** built with **C++** and **OpenCV**.  
The project transforms a live webcam feed into a military-inspired Heads-Up Display (HUD) capable of detecting, tracking, and engaging color-based targets.

---

# ✨ Features

### 🎥 Real-Time Camera
- Live webcam feed.
- Fullscreen display.
- Real-time rendering.

### 🎯 Target Detection
- HSV Color Detection.
- Contour Analysis.
- Largest Object Tracking.
- Bounding Box Generation.
- Target Center Calculation.

### 🖥️ Military HUD
- Dynamic Crosshair
- Target Lock Indicator
- System Status
- Radar Animation
- Altitude Scale
- Missile Status Panel
- Digital Clock
- Tactical Overlay

### 🚀 Missile Guidance
- Missile Launch (SPACE)
- Vector-based Target Tracking
- Smooth Missile Movement
- Automatic Target Following

### 💥 Future Features
- Explosion Effect
- Smoke Trail
- Thermal Vision
- Night Vision
- Compass
- Zoom Mode
- Multiple Target Tracking

---

# 🛠️ Technologies

- **C++17**
- **OpenCV 4.x**
- **Visual Studio 2022**

---

# 📂 Project Structure

```
AirDefenseSystem
│
├── Camera.h
├── Camera.cpp
│
├── Detector.h
├── Detector.cpp
│
├── Missile.h
├── Missile.cpp
│
├── HUD.h
├── HUD.cpp
│
├── Utils.h
├── Utils.cpp
│
├── AirDefenseSystem.cpp
│
└── README.md
```

---

# ⚙️ How It Works

## 1️⃣ Capture Frame

The camera continuously captures frames from the webcam.

```
Camera
      │
      ▼
Current Frame
```

---

## 2️⃣ Target Detection

Each frame is converted from **BGR** to **HSV**.

Then:

- Color Thresholding
- Morphological Operations
- Contour Detection
- Largest Contour Selection

Result:

```
Target
│
├── Bounding Box
├── Center
└── Found / Not Found
```

---

## 3️⃣ HUD Rendering

The HUD is drawn over the original camera frame.

Includes:

- Crosshair
- Radar
- Clock
- Altitude Scale
- System Log
- Missile Panel
- Lock Status

---

## 4️⃣ Missile Guidance

When the **SPACE** key is pressed:

```
Missile Position
        │
        ▼
Target Position

Direction Vector

↓

Missile += Direction × Speed
```

The missile automatically follows the moving target until impact.

---

# 🎮 Controls

| Key | Action |
|------|--------|
| SPACE | Launch Missile |
| ESC | Exit |

---

# 🧠 OOP Design

The project follows an object-oriented architecture.

```
Camera
     │
Detector
     │
Target
     │
HUD
     │
Missile
```

Each class has a single responsibility, making the project easier to maintain and extend.

---

# 🚀 Future Improvements

- AI Object Detection (YOLO)
- Multi-Target Tracking
- Heat Vision
- Night Vision
- Missile Smoke Effects
- Particle Explosion
- Audio Effects
- Minimap Radar
- Enemy Classification
- Threat Level Analysis

---


# 📈 Skills Demonstrated

- C++
- Object-Oriented Programming
- OpenCV
- Computer Vision
- Image Processing
- Vector Mathematics
- Real-Time Graphics
- Software Architecture

---

# 🚀 Getting Started

## Clone

```bash
git clone https://github.com/abouelfoutoh/Air-Defence-System-Simulation.git
```

## Open

Open the solution using:

```
Visual Studio 2022
```

## Build

```
Release x64
```

or

```
Debug x64
```

Run the project and allow camera access.

---

# 👨‍💻 Author

**Mohamed Abouelfoutoh**

- Computer Science Student
- MERN Stack Developer
- Passionate about Software Engineering, Computer Vision, and System Design.

---

# ⭐ Support

If you like this project, consider giving it a **⭐ Star** on GitHub.
