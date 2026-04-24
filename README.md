# Embedded UART Debugger (ESP01)
This project acts as a communication bridge between a PC (via HyperTerminal) and the **ESP-01 (WiFi module)**, enabling real-time debugging and monitoring.

---

## Features

* **Bidirectional UART Communication**

  * UART0 ↔ PC (HyperTerminal)
  * UART1 ↔ ESP-01

* **Interrupt-Based Data Handling**

  * Efficient and responsive communication using IRQs

* **Real-Time Debugging**

  * Send and receive data instantly between PC and ESP-01

* **Protocol Monitoring**

  * Debug ESP-01 AT commands in real-time

* **String-Based Buffer Handling**

  * Detects message completion using special characters (`\r`, `\n`, `>`)

---

## Hardware Used

* LPC2129 (ARM7)
* ESP-01 WiFi Module
* USB-to-UART Converter (for PC communication)

---

## Working Principle

* Data from PC (UART0) is received via interrupt
* Forwarded to ESP-01 (UART1)
* Response from ESP-01 is captured via UART1 interrupt
* Sent back to PC via UART0

Buffers are used to:

* Store incoming data
* Detect complete messages
* Ensure safe data transfer

---

## Use Cases

* Debugging ESP-01 AT Commands
* UART protocol testing
* Troubleshooting devices with uart communication

---

## Code Highlights

* `uart0rx_irq()` → Handles PC input
* `uart1rx_irq()` → Handles ESP-01 input
* Buffer flags (`hbuffullflag`, `ebuffullflag`) for synchronization
* Interrupt-driven design for efficient communication

---
## How to Run

1. Compile the code using Keil or GCC
2. Flash the `.hex` file to LPC2129
3. Connect:

   * UART0 → PC (via USB-to-UART)
   * UART1 → ESP-01
4. Open HyperTerminal / Serial Monitor
5. Send and observe AT commands and responses

---

## Author

**Amal Leven**