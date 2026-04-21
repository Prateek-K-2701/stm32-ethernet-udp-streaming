# STM32 Ethernet UDP Streaming

## Overview

This project demonstrates real-time data transmission from an STM32F767 microcontroller to a PC using UDP over Ethernet. The implementation uses the LwIP (Lightweight IP) stack to enable efficient and low-latency communication.

---

## Architecture

Sensor → STM32F767 → Ethernet (UDP) → PC

---

## Features

* UDP communication using LwIP
* Real-time data streaming
* Lightweight and low-latency transmission
* Embedded C implementation on STM32
* PC-side data reception using Python

---

## Hardware Used

* STM32F767 Nucleo Board
* Ethernet Interface (LAN8742A PHY)
* Sensor (optional, e.g., ADXL345)

---

## Software Used

* STM32CubeIDE
* LwIP Stack
* Embedded C
* Python (for UDP receiver)

---

## Example Output

AX:-0.73 AY:-0.72 AZ:0.02

---

## How to Run

### STM32 Side

1. Open the project in STM32CubeIDE
2. Build and flash the firmware
3. Connect the Ethernet cable

### PC Side

Run a UDP receiver script:

```bash
python udp_receiver.py
```

---

## UDP Receiver Example (Python)

```python
import socket

UDP_IP = "0.0.0.0"
UDP_PORT = 5005

sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
sock.bind((UDP_IP, UDP_PORT))

print("Listening for UDP data...")

while True:
    data, addr = sock.recvfrom(1024)
    print(data.decode())
```

---

## Notes

* Ensure both STM32 and PC are on the same network
* Configure correct IP address and port in firmware
* The .ioc file may not open depending on STM32CubeMX version

---

## Future Work

* Integrate CAN communication (STM32F446 → STM32F767)
* Add sensor data acquisition (HTU21D)
* Implement gateway architecture (CAN → Ethernet → PC)
* Add real-time visualization or dashboard

---

## Author

Prateek
