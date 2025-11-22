## Project Architecture
This project simulates a real-world automotive diagnostic scenario using a client-server model over a virtual CAN bus:

- **ECU Server (`receiver.c`)**: A C program that simulates the firmware on a 2-wheeler's Engine Control Unit. It listens for UDS requests on a raw SocketCAN socket and implements a basic parsing and response logic.
- **Diagnostic Client (`sender.py`)**: A Python script that emulates a professional scan tool. It uses the `python-can` library to construct and send UDS requests and to receive and interpret responses from the ECU.
- **Communication Bus (`vcan0`)**: The entire system runs on a single machine using the `vcan` kernel module, which provides a virtual CAN network interface for the ECU and client to communicate.

## Future Work
This proof-of-concept serves as the foundation for several advanced features:

- [ ] **Expand UDS Services**: Implement additional key diagnostic services like:
  - Read DTC (Diagnostic Trouble Codes) - SID `$19`
  - ECU Reset - SID `$11`
  - Security Access (Seed/Key) - SID `$27`
- [ ] **Implement Secure Bootloader**: Develop a secure bootloader that uses the UDS stack for firmware updates, incorporating services like:
  - Request Download - SID `$34`
  - Transfer Data - SID `$36`
- [ ] **Hardware Implementation**: Port the validated software to a real STM32 or ESP32 microcontroller to interact with a physical CAN bus.


This project has been ported to hardware. See the final bare-metal implementation here: [[Link to New Repo](https://github.com/ArshDrago/STM32-BareMetal-UDS.git)]
