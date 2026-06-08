# EdgeSense - TinyML Predictive Maintenance Node

EdgeSense is a personal Embedded IoT project for detecting abnormal vibration of a motor using an ESP32-S3 and MPU6050 sensor.  
The system processes vibration data directly on the edge device and sends real-time status to an MQTT web dashboard.

## Features

- ESP32-S3 based edge device
- MPU6050 vibration sensing
- Anomaly score calculation
- NORMAL / ABNORMAL status detection
- LED alert output
- MQTT communication
- Web dashboard for real-time monitoring
- TinyML autoencoder training workflow

## Hardware

| Component | Description |
|---|---|
| ESP32-S3 N16R8 | Main microcontroller |
| MPU6050 | 3-axis accelerometer sensor |
| LED | Local abnormal alert |
| 220Ω resistor | LED current limiting |
| Breadboard | Prototype circuit |
| Jumper wires | Connections |

## Wiring

| MPU6050 / LED | ESP32-S3 |
|---|---|
| MPU6050 VCC | 3.3V |
| MPU6050 GND | GND |
| MPU6050 SDA | GPIO8 |
| MPU6050 SCL | GPIO9 |
| LED Anode | GPIO14 through 220Ω resistor |
| LED Cathode | GND |

## System Architecture

```text
Motor
  ↓
MPU6050 vibration sensor
  ↓ I2C
ESP32-S3
  ↓
Anomaly score calculation
  ↓
NORMAL / ABNORMAL detection
  ↓
LED alert + MQTT publish
  ↓
Web DashboardS