
# ESP32 Static IP Configuration using Wi-Fi

## 1. Project Overview

This project demonstrates how to configure a Static IP Address on an ESP32 microcontroller using Wi-Fi communication in the Wokwi simulation environment.

The ESP32 connects to the Wokwi wireless network using manually configured network settings instead of obtaining an IP address automatically through DHCP.

The project displays the network configuration details on the Serial Monitor after a successful Wi-Fi connection.

## 2. Objectives

- Understand Wi-Fi communication in IoT.
- Configure ESP32 in Station Mode.
- Implement Static IP configuration.
- Configure Gateway and Subnet Mask.
- Set Primary and Secondary DNS addresses.
- Connect ESP32 to a Wi-Fi network.
- Monitor connection status using the Serial Monitor.
- Understand the difference between DHCP and Static IP.

## 3. Tools and Technologies

- **Microcontroller:** ESP32
- **Simulation Platform:** Wokwi
- **Programming Language:** C++
- **Framework:** Arduino Framework
- **Library:** WiFi.h
- **Development Environment:** PlatformIO

## 4. Network Configuration

The following network settings are used in this project:

- Wi-Fi SSID: Wokwi-GUEST
- Password: Empty
- Static IP Address: 10.10.0.50
- Gateway: 10.10.0.1
- Subnet Mask: 255.255.255.0
- Primary DNS: 8.8.8.8
- Secondary DNS: 8.8.4.4

## 5. Project Structure

The project contains the following files:

- `src/main.cpp` – Contains the ESP32 Static IP configuration and Wi-Fi connection code.
- `platformio.ini` – Contains the PlatformIO project configuration.
- `diagram.json` – Defines the ESP32 components used in the Wokwi simulation.
- `wokwi.toml` – Configures the Wokwi simulation environment.

## 6. Working Procedure

The project follows these steps:

1. Initialize Serial Communication at 115200 baud rate.
2. Set ESP32 to Station Mode using `WiFi.mode(WIFI_STA)`.
3. Configure the Static IP Address, Gateway, Subnet Mask, and DNS.
4. Connect ESP32 to the Wokwi Wi-Fi network using `WiFi.begin()`.
5. Wait for the Wi-Fi connection.
6. Check the connection status using `WiFi.status()`.
7. Display the assigned network configuration on the Serial Monitor.
8. Monitor the Wi-Fi connection status continuously.

## 7. DHCP vs Static IP Comparison

### IP Address Assignment

**DHCP:** The IP address is assigned automatically by the network.

**Static IP:** The IP address is configured manually by the user.

### Configuration Method

**DHCP:** Requires less manual configuration.

**Static IP:** Network settings must be configured manually.

### Address Predictability

**DHCP:** The IP address may change over time.

**Static IP:** The IP address remains fixed unless changed manually.

### Advantages

**DHCP:** Easy to use and saves configuration time.

**Static IP:** Provides a consistent address for a device.

### Disadvantages

**DHCP:** The device may receive a different IP address.

**Static IP:** Incorrect settings can cause network problems.

### Practical Applications in IoT

**DHCP:** Suitable for ordinary IoT devices connecting to Wi-Fi.

**Static IP:** Useful for IoT servers and devices that require a fixed IP address.

## 8. Expected Output

After running the Wokwi simulation, the Serial Monitor displays:

```text
ESP32 Static IP Homework

Configuring Static IP...
Static IP Configuration Applied!

Connecting to WiFi...

WiFi Connected Successfully!

Network Configuration:

IP Address: 10.10.0.50
Gateway: 10.10.0.1
Subnet Mask: 255.255.255.0
Primary DNS: 8.8.8.8
Secondary DNS: 8.8.4.4
```

## 9. Results

The ESP32 successfully connects to the Wokwi Wi-Fi network using the configured Static IP settings.

The Serial Monitor displays the IP address, Gateway, Subnet Mask, and DNS information.

This demonstrates the implementation of Static IP configuration and Wi-Fi connectivity in an IoT simulation environment.

## 10. Conclusion

In this project, Static IP configuration was successfully implemented on an ESP32 using the Wokwi simulation platform.

The practical helped demonstrate Wi-Fi Station Mode, manual network configuration, DNS settings, and connection monitoring.

It also provided an understanding of the differences between DHCP and Static IP addressing and their applications in IoT systems.

## 11. Simulation Platform

The project was developed and tested using Wokwi.

Wokwi Project:https://wokwi.com/projects/482308562318131201

GitHub Repository: https://github.com/noorhami0000-cyber/24-NTU-CS-FL-1092
