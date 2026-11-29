# CAN-Bus-Fuzzer

High-speed SLCAN bridge firmware using the ESP32 native TWAI driver.  
This firmware implements LAWICEL SLCAN on an ESP32 with an SN65HVD230 transceiver for raw CAN sniffing, logging, and fuzzing.

![Hardware Schematic](Images/1.svg)

## Overview

CAN-Bus-Fuzzer runs the ESP32 TWAI peripheral directly, avoiding heavy libraries.  
It is designed for reliable, high-volume CAN traffic capture and interaction using standard tools like SavvyCAN.

For a detailed explanation, wiring tutorial, and background, see the blog post:  
https://sectornull.com/diy-10-can-bus-fuzzer/

## Hardware

- MCU: ESP32 (Wemos D1 R32 or equivalent)
- Transceiver: SN65HVD230 (3.3V)
- Serial: 115200 baud (However the more speed is better for example 921600 baud but most of the tools just support 115200 so this baud will just do fine)

## Wiring Pinout

| Signal | ESP32 | SN65HVD230 | OBD2 |
|--------|-------|-------------|------|
| CAN High | - | CANH | Pin 6 |
| CAN Low | - | CANL | Pin 14 |
| Ground | GND | GND | Pin 5 (Signal Ground) |
| CAN TX | IO4 | TXD | - |
| CAN RX | IO5 | RXD | - |
| VCC | 3.3V | VCC | - |

Ground from OBD2 Pin 5 must be tied to both SN65HVD230 and ESP32 ground. Without a common ground reference, CAN data will be unreliable.

## Firmware Usage

1. Install ESP32 support in Arduino IDE.
2. Flash the firmware to the ESP32.
3. On Linux, grant access to the serial port:
sudo chmod a+rw /dev/ttyUSB0# CAN-Bus-Fuzzer

High-speed SLCAN bridge firmware using the ESP32 native TWAI driver.  
This firmware implements LAWICEL SLCAN on an ESP32 with an SN65HVD230 transceiver for raw CAN sniffing, logging, and fuzzing.

![Hardware Schematic](Images/1.svg)

## Overview

CAN-Bus-Fuzzer runs the ESP32 TWAI peripheral directly, avoiding heavy libraries.  
It is designed for reliable, high-volume CAN traffic capture and interaction using standard tools like SavvyCAN.

For a detailed explanation, wiring tutorial, and background, see the blog post:  
https://sectornull.com/diy-10-can-bus-fuzzer/

## 📂 Example Packets & Logs
Captured datasets for benchmarking and reverse engineering.

| File Name | Format | Description | Download |
| :--- | :---: | :--- | :---: |
| **prius-decoded** | `.txt` | Decoded PIDs and function mappings for 2010 Prius | [📥 Download](Example%20Packets/prius-decoded.txt) |
| **prius-filtered-log** | `.csv` | Cleaned traffic log with noise removed | [📥 Download](Example%20Packets/prius-filtered-log.csv) |
| **prius-saved-log** | `.csv` | Full session raw capture log | [📥 Download](Example%20Packets/prius-saved-log.csv) |

---

## 🖼️ Hardware Visualization
![System Schematic](Images/1.svg)

## Hardware

- MCU: ESP32 (Wemos D1 R32 or equivalent)
- Transceiver: SN65HVD230 (3.3V)
- Serial: 1152000 baud  (more high speed serial is recommended btw but we'll use 115200 because some of the tools doesn't support higher speeds than this)
## Wiring Pinout

| Signal | ESP32 | SN65HVD230 | OBD2 |
|--------|-------|-------------|------|
| CAN High | - | CANH | Pin 6 |
| CAN Low | - | CANL | Pin 14 |
| Ground | GND | GND | Pin 5 (Signal Ground) |
| CAN TX | IO4 | TXD | - |
| CAN RX | IO5 | RXD | - |
| VCC | 3.3V | VCC | - |

Ground from OBD2 Pin 5 must be tied to both SN65HVD230 and ESP32 ground. Without a common ground reference, CAN data will be unreliable.

## Firmware Usage

1. Install ESP32 support in Arduino IDE.
2. Flash the firmware to the ESP32.
3. On Linux, grant access to the serial port:
sudo chmod a+rw /dev/ttyUSB0
```bash
sudo chmod a+rw /dev/ttyUSB0
```
    
4. Open SavvyCAN (or similar SLCAN tool) at **921600 baud** and enable the bus.

## Example Logs

Example packet captures and logs are provided in the `Example Packets` directory for testing and analysis.

## Blog Reference

Full documentation, wiring guide, and project notes are available at:  
https://sectornull.com/diy-10-can-bus-fuzzer/

## License

MIT License


---

## Learn CAN bus hacking hands-on

This tool comes from what we teach at **[Ocsaly Academy](https://ocsaly.com/?utm_source=github&utm_medium=readme&utm_campaign=repos&utm_content=canfuzzer_footer)**. In **[Car Electronics & Car Hacking: Diagnose, Fix and Hack](https://ocsaly.com/courses/can-bus-hacking/?utm_source=github&utm_medium=readme&utm_campaign=repos&utm_content=canfuzzer_course)** you sniff, decode and replay a real car's CAN traffic with simple do-it-yourself tools like this one, then use it to diagnose faults. 7+ hours of video, lifetime access.

Free reference: **[ECU pinouts for 207 Bosch, Siemens and Delphi ECUs](https://ocsaly.com/ecu-pinouts/?utm_source=github&utm_medium=readme&utm_campaign=repos&utm_content=canfuzzer_pinouts)**
