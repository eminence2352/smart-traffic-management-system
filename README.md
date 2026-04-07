# Smart 4-Way Traffic Control System

**Course:** Digital System Design (DSD) Lab  
**Institution:** Bangladesh University of Professionals (BUP)

## Group Members
- Sajid Al Adeeb (23524202030)
- Taqi Tahmid (23524202110)
- Sumehra Afsheen Nuha (23524202122)
- Tamim Shahriar (23524202130)

## Project Overview
This project is a hybrid digital system that combines pure hardware sequential logic with microcontroller-based combinational logic. It manages a 4-way intersection using a standard timer sequence (driven by an NE555 Timer and 74HC161 Counter). If IR sensors detect a single vehicle waiting at a red light while the other lanes are empty, the system dynamically overrides the timer to grant priority to that specific lane.

## How It Works
1. **Normal Mode:** A 555 Timer clocks a 2-bit counter, cycling the intersection through 4 standard states (N/S Green -> N/S Yellow -> E/W Green -> E/W Yellow).
2. **Priority Mode:** An Arduino reads 4 IR sensors. If exactly 1 sensor is triggered, the Arduino outputs a 2-bit lane address and a HIGH override signal.
3. **Routing:** A 74HC157 Multiplexer (MUX) receives both the Timer data and the Arduino data. The Arduino override signal connects to the MUX Select line, seamlessly switching control of the intersection lights between the two logic sources.

## Arduino Pin Configuration
### Inputs
- Pin 2: IR Sensor North
- Pin 3: IR Sensor East
- Pin 4: IR Sensor South
- Pin 5: IR Sensor West

### Outputs
- Pin 8 (Override/Select): Connects to Pin 1 of the 74HC157 MUX
- Pin 9 (Bit A): Connects to Input 1B of the 74HC157 MUX
- Pin 10 (Bit B): Connects to Input 2B of the 74HC157 MUX

## Sensor Wiring
- IR Sensor N (OUT) -> Arduino D2
- IR Sensor E (OUT) -> Arduino D3
- IR Sensor S (OUT) -> Arduino D4
- IR Sensor W (OUT) -> Arduino D5
- Connect all IR Sensor VCC to 5V rail.
- Connect all IR Sensor GND to GND rail.

## MUX (74HC157) Wiring
- Pin 1 (Select) <- Arduino D8 (Override Signal)
- Pin 2 (Input 1A) <- Counter IC Bit A (From 74HC161)
- Pin 3 (Input 1B) <- Arduino D9 (Bit A Override)
- Pin 4 (Output 1Y) -> To Logic Gates for LED Decoding
- Pin 5 (Input 2A) <- Counter IC Bit B (From 74HC161)
- Pin 6 (Input 2B) <- Arduino D10 (Bit B Override)
- Pin 7 (Output 2Y) -> To Logic Gates for LED Decoding
- Pin 8 (GND) -> Ground
- Pin 15 (Strobe/E) -> Ground (must be grounded to enable chip)
- Pin 16 (VCC) -> 5V

## Arduino Code
- Primary C++ source: [arduino/smart_traffic_controller.cpp](arduino/smart_traffic_controller.cpp)
- Arduino IDE sketch version: [arduino/smart_traffic_controller.ino](arduino/smart_traffic_controller.ino)
