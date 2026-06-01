# Real-Time Ball Tracking and Robot Control using OpenCV & Arduino

## Overview

This project implements a real-time computer vision system that detects a red ball using OpenCV and communicates its position to an Arduino-controlled robot through serial communication.

The system processes live camera frames, identifies the ball's position, and sends the coordinates to the Arduino, enabling robotic interaction based on visual input.

---

## Features

- Real-time video processing
- Red object detection using HSV color segmentation
- Contour detection and filtering
- Object center localization
- Serial communication with Arduino
- Automatic coordinate transmission
- Live visualization of detected objects

---

## Technologies Used

- Python
- OpenCV
- NumPy
- PySerial
- Arduino

---

## System Workflow

Camera Input
↓
HSV Color Conversion
↓
Red Color Segmentation
↓
Contour Detection
↓
Object Localization
↓
Coordinate Extraction
↓
Serial Communication
↓
Arduino Response

---

## Detection Method

The system:

1. Captures frames from a webcam.
2. Converts frames from BGR to HSV color space.
3. Applies red color masks.
4. Detects contours.
5. Identifies the largest valid object.
6. Calculates the center coordinates.
7. Sends coordinates to Arduino.

Example output:

```text
KICK SENT: 320,180
```

---

## Applications

- Robot Soccer
- Autonomous Navigation
- Object Tracking
- Industrial Automation
- Computer Vision Research

---

## Skills Demonstrated

- Computer Vision
- OpenCV
- Embedded Systems
- Robotics
- Arduino Programming
- Serial Communication
- Real-Time Image Processing
- Object Detection

---

## Installation

```bash
pip install opencv-python numpy pyserial
```

## Run

```bash
python main.py
```

---

Webcam
   ↓
OpenCV Detection
   ↓
Ball Coordinates (X,Y)
   ↓
Serial Communication
   ↓
Arduino Controller
   ↓
Robot Action



## Author

Duha Aly

Computer and Data Science Student (Class of 2027)

Interests:
- Artificial Intelligence
- Computer Vision
- Robotics
- Embedded Systems
