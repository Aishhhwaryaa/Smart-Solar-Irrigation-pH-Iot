# Smart Solar-Powered Irrigation and pH Monitoring System with IoT

## 1. Project Overview

The Smart Solar-Powered Irrigation and pH Monitoring System with IoT is designed to improve agricultural efficiency through automation, renewable energy and real-time monitoring.

The system combines solar tracking, automatic irrigation, soil moisture detection and pH monitoring to reduce water wastage, manual effort and dependence on conventional electricity.

## 2. Objectives

- Automate irrigation based on soil moisture levels.
- Monitor water pH and identify abnormal values.
- Track sunlight using a single-axis solar tracking mechanism.
- Use solar energy for sustainable operation.
- Enable remote monitoring through IoT.
- Provide alerts and notifications to farmers.

## 3. Hardware Components

- Arduino UNO
- NodeMCU ESP8266
- Solar Panel
- Rechargeable Battery
- Battery Management System (BMS)
- LDR Sensors
- DC Motor and Motor Driver
- Soil Moisture Sensors
- pH Sensor
- Relay Module
- DC Water Pump
- 16x2 LCD Display
- Connecting Wires and Pipes

## 4. Software and Technologies

- Arduino IDE
- Embedded C
- Blynk IoT Platform
- ESP8266 Wi-Fi Module
- Internet of Things (IoT)

## 5. Working Principle

### Solar Tracking
Two LDR sensors detect sunlight intensity. The DC motor adjusts the solar panel position to improve solar energy capture.

### Automatic Irrigation
Soil moisture sensors measure the moisture content. When the moisture level falls below the predefined threshold, the Arduino activates the water pump through a relay. The pump switches off when sufficient moisture is restored.

### pH Monitoring
The pH sensor monitors water quality. Values outside the specified range of 6 to 7 are identified as abnormal.

### IoT Monitoring
The NodeMCU ESP8266 provides Wi-Fi connectivity. Sensor readings are displayed on the LCD and transmitted to the Blynk IoT platform. Push notifications and email alerts help farmers monitor system activity remotely.

## 6. Key Features

- Solar-powered operation
- Single-axis solar tracking
- Automatic water pump control
- Real-time soil moisture monitoring
- Water pH monitoring
- IoT-based remote monitoring
- Mobile notifications and email alerts
- Reduced water and energy wastage

## 7. Applications

- Smart agriculture
- Automated irrigation systems
- Greenhouses
- Sustainable farming
- Remote agricultural monitoring

## 8. Future Scope

- Weather-based irrigation scheduling
- Advanced crop-specific irrigation models
- Extended agricultural monitoring
- Integration with additional IoT sensors
- Large-scale agricultural deployment

## 9. Repository Contents

- `projectcode.ino` – Arduino project source code.
- `README.md` – Project description and documentation.

## 10. Conclusion

The proposed system integrates renewable energy, automation and IoT technologies to support efficient irrigation and agricultural monitoring. It provides a sustainable approach to reducing water wastage, manual intervention and dependence on grid electricity.
