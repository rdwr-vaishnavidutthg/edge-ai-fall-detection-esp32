# Real-Time Edge AI Fall Detection Using ESP32 and MPU6050

## 1. Project Details

**Project Title:** Real-Time Edge AI Fall Detection Using ESP32 and MPU6050

**Project Team Members:**
- Member 1: H G Vaishnavi Dutt 
- Member 2: Prerana S Naik
- Member 3: Vijay Kumar K

**Project Guide:** Dr. Umadevi V ,Professor

**College Affiliation:**

Postgraduate, M.Tech First Semester, Department of Computer Science and Engineering, B.M.S. College of Engineering, P.O. Box No. 1908, Bull Temple Road, Bengaluru, Karnataka, 560019, India.

**Project Duration:** October 2026 – January 2027

## 2. Project Overview

This project implements a real-time Edge AI-based fall detection system using an ESP32 microcontroller and MPU6050 accelerometer sensor.

The system collects motion data and classifies activities into three categories: Fall, Idle and Walking.

A machine learning model is developed using Edge Impulse and deployed on the ESP32 using an INT8 quantized model.

When a fall is detected with a confidence score of 80% or higher, a buzzer is activated to generate an alert. Blynk notification functionality is also provided when network connectivity is available.

## 3. Hardware Components

- ESP32 Microcontroller
- MPU6050 Accelerometer and Gyroscope
- Active Buzzer
- Connecting wires
- Power supply

## 4. Software and Technologies

- Arduino IDE
- Edge Impulse Studio
- Python
- C/C++
- Blynk IoT

## 5. Working Methodology

1. MPU6050 collects motion data.
2. ESP32 reads the sensor values.
3. Sensor data is collected at 50 Hz.
4. Edge Impulse processes the data using spectral analysis.
5. The trained INT8 model classifies the activity as Fall, Idle or Walking.
6. When fall confidence reaches 80% or above, the buzzer is activated.

## 6. Dataset

The dataset contains 60 CSV recordings:

- Fall: 20 recordings
- Idle: 20 recordings
- Walking: 20 recordings

## 7. Deployment Performance Evaluation

| Metric | Measured Value |
|---|---|
| Inference Latency | [Measure in ms] |
| RAM Usage | [Measure in KB] |
| Flash Usage | [Measure in KB] |
| Model Accuracy | [Verified test accuracy] |

## 8. Real-World Demonstration

The system is evaluated under three representative activities:

- Idle: Person remains stationary.
- Walking: Person performs normal walking.
- Fall: A controlled simulated fall is performed.

The ESP32 displays the predicted class and confidence through the Serial Monitor. The buzzer activates when a fall is detected.

## 9. Demo Video

YouTube Link: [Paste your video URL here]

## 10. Project Repository

Source code, dataset and project documentation are maintained in this repository.
