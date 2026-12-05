# Smart Office Energy Management System Using ESP32

## Authors

**Natalia M. Millán Maldonado**  
**Luis A. Reyes Santos**

Universidad Ana G. Méndez  
Gurabo Campus  
Electrical Engineering Department  
Microprocessors and Laboratory  
Professor: Daniel Mera Romo  
December 2026

---

## Table of Contents

- Abstract
- Introduction
- Project Objectives
- Technical Design Specifications
- Circuit Design and Implementation
- System Operation
- Firmware Description
- Communication Protocols
- System Flowcharts
- System Validation
- Electrical Measurements
- Development Troubleshooting
- Electrical Safety
- Project Budget
- Discussion of Results
- Future Improvements
- Conclusion
- Source Code
- Project Documentation
- References

## 1. Abstract

This project presents a Smart Office Energy Management
System using two ESP32 microcontrollers in a Master–Slave
architecture.

The Master monitors motion and ambient illumination using
a PIR sensor and an LDR. A D4184 MOSFET regulates two
12 V LED bars through Pulse Width Modulation (PWM), while
a relay controls a DC fan simulating an air conditioning
unit.

Both loads are programmed to be disabled after ten seconds
without an active motion signal. The Slave receives system
data through UART and displays operating conditions on a
16×2 I2C LCD.

External power supplies provide the required operating
voltages. The design aims to reduce unnecessary energy
consumption through occupancy-based automation and
daylight-responsive lighting.

**Keywords:** ESP32, Master–Slave, UART, I2C, PWM,
Smart Office, Energy Management.

## 2. Introduction

Conventional offices often rely on manual lighting and
air conditioning control. Lights may remain at full
intensity despite sufficient daylight, while cooling
systems may continue operating in unoccupied rooms.

This lack of automatic adaptation increases unnecessary
energy consumption and operating costs.

The proposed PVC prototype demonstrates automatic lighting
regulation and occupancy-based fan switching.

The system integrates embedded sensing, power switching,
communication protocols, and local monitoring into a
practical energy management application.

## 3. Project Objectives

- Develop an automatic office energy management system.
- Reduce unnecessary operation of electrical loads.
- Implement motion-based occupancy detection.
- Regulate artificial lighting according to ambient light.
- Implement PWM control using a D4184 MOSFET.
- Control a DC fan through a relay module.
- Establish UART communication between two ESP32 boards.
- Display operating conditions through an I2C LCD.
- Develop and validate a functional physical prototype.
- Apply microprocessor and electrical engineering concepts
  to a real-world application.

## 4. Technical Design Specifications

### 4.1 System Architecture

The final system uses two ESP32 microcontrollers configured
in a Master–Slave architecture.

The Master performs sensor acquisition and electrical load
control, while the Slave independently handles system
visualization.

### ESP32 Master

- PIR motion detection.
- LDR analog measurements.
- Occupancy determination.
- Inactivity timing.
- PWM lighting regulation.
- Relay-based fan control.
- UART data transmission.
- Serial Monitor diagnostics.

### ESP32 Slave

- UART data reception.
- Message identification and validation.
- I2C LCD communication.
- Real-time system visualization.
- Communication timeout detection.
- Automatic LCD page rotation.

### 4.2 Hardware Specifications

| Component | Specification | Function |
|---|---|---|
| Microcontrollers | 2 ESP32 WROOM DA | Master–Slave control |
| PIR Sensor | HC-SR501 | Motion detection |
| LDR | Voltage divider | Ambient illumination |
| LED Bars | Two 12 V DC bars | Office lighting |
| MOSFET | D4184 | PWM switching |
| Relay | 5 V module | Fan switching |
| DC Fan | 3–6 V DC | Simulated air conditioning |
| LCD | 16×2 I2C | System monitoring |
| Flyback Diode | 1N5408 | Inductive load protection |
| Power Supplies | External DC | Power distribution |
| Structure | PVC | Physical prototype |

### 4.3 System Parameters

| Parameter | Value |
|---|---|
| Number of ESP32 Controllers | 2 |
| ADC Resolution | 12 bits |
| ADC Range | 0–4095 |
| PWM Resolution | 8 bits |
| PWM Range | 0–255 |
| PWM Frequency | 1 kHz |
| UART Baud Rate | 9600 bps |
| UART Configuration | 8N1 |
| I2C Clock Frequency | 100 kHz |
| LCD Address | 0x27 |
| PIR Calibration Time | 60 seconds |
| Programmed Inactivity Timeout | 10 seconds |
| PWM Update Interval | 200 ms |
| UART Transmission Interval | 1000 ms |
| LCD Update Interval | 3000 ms |
| Communication Timeout | 5000 ms |
| USB Serial Monitor | 115200 bps |

## 5. Circuit Design and Implementation

### 5.1 Master GPIO Configuration

| Component | GPIO | Configuration |
|---|---|---|
| PIR Sensor | 27 | Digital input |
| LDR Sensor | 35 | Analog input |
| D4184 MOSFET | 25 | PWM output |
| Relay Module | 26 | Digital output |
| UART TX2 | 17 | Data transmission |
| UART RX2 | 16 | Configured UART input |
| GND | GND | Common reference |

### 5.2 Slave GPIO Configuration

| Component | GPIO | Configuration |
|---|---|---|
| UART RX2 | 16 | Data reception |
| UART TX2 | 17 | Configured UART output |
| LCD SDA | 21 | I2C data |
| LCD SCL | 22 | I2C clock |
| GND | GND | Common reference |

### 5.3 PIR Sensor

The HC-SR501 PIR sensor is connected to GPIO 27 of the
Master ESP32.

The sensor detects motion inside the office and provides
a digital signal used to determine the occupancy state.

### 5.4 LDR Voltage Divider

The LDR is connected toward the 3.3 V supply, while a
10 kΩ fixed resistor is connected toward ground.

The voltage divider output is connected to GPIO 35
of the Master ESP32.

The ESP32 converts the analog voltage into a digital
value using its 12-bit ADC.

### 5.5 MOSFET Lighting Control

The D4184 MOSFET module is controlled through GPIO 25.

The ESP32 generates a PWM signal with a frequency of
1 kHz and an 8-bit resolution.

This signal regulates the operation of the two 12 V
LED bars according to ambient illumination.

### 5.6 Relay and Fan Control

The active-high relay module is connected to GPIO 26.

Its normally open contact switches the DC fan supply.

A 1N5408 flyback diode is connected across the DC fan,
with its cathode toward the positive terminal and its
anode toward the negative terminal.

The fan represents an air conditioning unit within
the physical prototype.

### 5.7 Circuit Diagram

![Master-Slave Circuit Diagram](Hardware/Circuit_Diagram.png)

*Master–Slave circuit diagram showing the sensor
connections, PWM lighting control, relay-based fan
control, UART communication, and I2C LCD.*

### 5.8 External Power Supplies

The final design uses external DC power supplies instead
of buck converters.

| Circuit | Nominal Voltage |
|---|---|
| LED Bars | 12 V DC |
| Relay Module | 5 V DC |
| DC Fan Supply | 5 V DC |
| PIR Sensor | 5 V DC |
| I2C LCD | 5 V DC |
| LDR Voltage Divider | 3.3 V DC |
| ESP32 Supply Inputs | 5 V DC |

A common signal ground is required between interconnected
circuits.

The I2C signal voltage must be compatible with the ESP32
GPIO voltage ratings.

## 6. System Operation

### 6.1 System Initialization

When the system is powered on, the Master initializes
the GPIO pins, ADC, PWM channel, Serial Monitor, and
UART communication.

The MOSFET and relay outputs are initially set to LOW.

The Slave initializes UART communication and the
16×2 I2C LCD.

### 6.2 PIR Calibration

The PIR sensor undergoes a 60-second warm-up period.

During calibration, the Master transmits a countdown
message every second to the Slave.

The LCD displays:

    PIR CALIBRATION
    Wait: 60 sec

After calibration, the Master sends a READY message.

The LCD displays:

    SYSTEM READY
    WAITING DATA

### 6.3 Occupancy Detection

The Master continuously monitors the PIR sensor.

Each time the PIR output is HIGH, the last motion
timestamp is updated.

The office is classified as occupied while less than
ten seconds have elapsed since the last active
motion signal.

The PIR sensor detects movement rather than stationary
human presence.

### 6.4 Automatic Lighting Regulation

The LDR sensor is sampled every 200 ms.

The ADC readings are normalized using the calibrated
reference values:

- Minimum ADC: 1100.
- Maximum ADC: 4095.

The relative ambient illumination is calculated using:

    L = 100 × (ADC - 1100) / (4095 - 1100)

The calculated value is limited to the range 0–100%.

When the office is occupied:

    PWM = round(255 × (1 - L/100))

When the office is unoccupied:

    PWM = 0

The PWM duty cycle is calculated using:

    Duty Cycle (%) = 100 × PWM / 255

The relative illumination percentage is not a calibrated
lux measurement. The PWM duty cycle does not represent
a directly measured luminous intensity percentage.

### 6.5 Fan Operation

The DC fan is activated whenever the office is classified
as occupied.

When the office becomes unoccupied, the relay is
deactivated and the fan turns off.

Fan operation depends on occupancy rather than
temperature measurements.

### 6.6 Automatic Load Deactivation

The firmware is programmed to deactivate both electrical
loads after ten seconds without an active PIR signal.

The following output conditions are established:

- MOSFET PWM: 0.
- LED bars: OFF.
- Relay: OFF.
- DC fan: OFF.

The LCD displays:

    OFFICE EMPTY
    ALL LOADS OFF

The physical inactivity turn-off timing remains under
review and requires additional verification.

## 7. Firmware Description

The firmware was developed using the Arduino-ESP32
programming environment.

### 7.1 Master Firmware

The Master firmware implements:

- GPIO initialization.
- 12-bit ADC configuration.
- 8-bit PWM configuration.
- PIR calibration.
- Motion detection.
- Occupancy determination.
- Fan control.
- Ambient illumination calculations.
- PWM duty cycle calculations.
- UART data transmission.
- Serial Monitor diagnostics.

The firmware uses millis() for periodic scheduling
of sensor measurements, PWM updates, and data
transmission.

The PWM output is updated only when the calculated
value differs from its previous value.

UART messages are transmitted every second or
immediately when the occupancy state changes.

### Master Functions

| Function | Description |
|---|---|
| setup() | Initializes hardware and communication |
| loop() | Executes the continuous control sequence |
| sendData() | Transmits system information through UART |
| analogRead() | Reads the LDR voltage |
| digitalRead() | Reads the PIR state |
| digitalWrite() | Controls the relay |
| ledcAttach() | Configures the PWM channel |
| ledcWrite() | Updates the MOSFET PWM output |
| millis() | Provides periodic timing |

### 7.2 Slave Firmware

The Slave firmware receives ASCII messages from the
Master through UART communication.

Received characters are accumulated in a 100-byte
buffer until a newline character is detected.

Messages exceeding the buffer capacity are discarded.

The received operational data is extracted using
sscanf() and validated before updating the system
information.

The LCD is updated only when its displayed content
changes, reducing display flicker and unnecessary
I2C communication.

### Slave Functions

| Function | Description |
|---|---|
| setup() | Initializes UART and the I2C LCD |
| loop() | Handles reception and LCD timing |
| receiveData() | Receives and buffers UART characters |
| processData() | Identifies and validates messages |
| updateLCD() | Displays current system information |
| writeLCD() | Updates LCD lines when necessary |
| sscanf() | Extracts received data fields |
| snprintf() | Formats LCD information |

### 7.3 Software Requirements

- Arduino IDE.
- Arduino-ESP32 board package 3.x.
- Wire.h library.
- LiquidCrystal_I2C.h library.

## 8. Communication Protocols

### 8.1 UART Communication

UART communication connects the Master and Slave ESP32
controllers.

| Parameter | Configuration |
|---|---|
| Baud Rate | 9600 bps |
| Data Bits | 8 |
| Parity | None |
| Stop Bits | 1 |

Physical connection:

    Master GPIO 17 (TX2) --> Slave GPIO 16 (RX2)
    Master GND          --> Slave GND

The system uses ASCII messages terminated by a
newline character.

### 8.2 UART Message Format

| Message | Description |
|---|---|
| CAL,n | PIR warm-up with n seconds remaining |
| READY | PIR warm-up completed |
| DATA,o,a,l,p,d,f | Operational system information |

Operational data structure:

    DATA,occupied,ADC,lightPercentage,PWM,duty,fanStatus

Example:

    DATA,1,2800,56.8,110,43.1,1

### Data Validation

| Parameter | Valid Range |
|---|---|
| Occupancy | 0–1 |
| ADC | 0–4095 |
| Relative Light | 0–100% |
| PWM | 0–255 |
| Duty Cycle | 0–100% |
| Fan Status | 0–1 |

Invalid operational messages are rejected.

### 8.3 I2C Communication

The Slave communicates with the LCD through I2C.

| Parameter | Configuration |
|---|---|
| SDA | GPIO 21 |
| SCL | GPIO 22 |
| LCD Address | 0x27 |
| Clock Frequency | 100 kHz |
| LCD Dimensions | 16×2 |

### 8.4 Communication Timeout

If no valid communication is received for five seconds,
the Slave displays:

    CONNECTION LOST
    WAITING MASTER

The system resumes normal visualization when valid
operational data is received again.

## 9. LCD Visualization

When the office is occupied, the LCD rotates between
three information pages every three seconds.

### Page 1: Occupancy and Fan Status

    OFFICE OCCUPIED
    AC: ON

### Page 2: Ambient Illumination and Duty Cycle

    Ambient: 56.8%
    LED: 43.1%

### Page 3: ADC and PWM

    LDR ADC: 2800
    PWM: 110/255

### Unoccupied Office

    OFFICE EMPTY
    ALL LOADS OFF

## 10. System Flowcharts

### 10.1 ESP32 Master Controller

![Master Flowchart](Flowcharts/Master_Flowchart.png)

*Flowchart of the ESP32 Master controller illustrating
system initialization, PIR calibration, occupancy
detection, PWM lighting regulation, relay-based fan
control, UART data transmission, and continuous
system monitoring.*

### 10.2 ESP32 Slave Controller

![Slave Flowchart](Flowcharts/Slave_Flowchart.png)

*Flowchart of the ESP32 Slave controller illustrating
system initialization, UART data reception, message
processing, data validation, communication timeout
detection, and continuous system status monitoring
through the I2C LCD.*

## 11. System Validation

### 11.1 LDR Calibration and Calculated PWM

The LDR was evaluated under different illumination
conditions.

| Condition | ADC | Relative Light | Calculated PWM |
|---|---:|---:|---:|
| Darkness | 1100 | 0% | 255 |
| Ambient Light | 2800 | 56.8% | 110 |
| Flashlight | 4095 | 100% | 0 |

The results demonstrate the inverse relationship
between ambient illumination and the calculated
PWM output.

### 11.2 Final Functional Verification

| Test | Expected Result | Result |
|---|---|---|
| Motion Detection | Fan ON and PWM enabled | Pass |
| No Motion Signal for 10 s | Both loads OFF | Delayed / Under Review |
| Light Variation | PWM varies inversely | Pass |
| Integrated LCD | Valid system status | Pass |
| UART Interrupted | Connection loss message | Pass |
| Extended Run | No unexpected reset | Pass |

The results demonstrate successful operation of the
main control and communication functions.

The inactivity timing requires additional bench
verification.

Long-term system reliability remains a subject
for future evaluation.

## 12. Electrical Measurements

The following voltage measurements were recorded
during the final prototype evaluation.

| Circuit | Nominal Voltage | Measured Voltage |
|---|---:|---:|
| LED Supply | 12 V | 12.1 V |
| Peripheral Supply | 5 V | 4.7 V |
| LDR Reference | 3.3 V | 3.2 V |
| ESP32 Supplies | 5 V | 4.7 V |

Further evaluation of power supply conditioning
and regulation margins is recommended.

## 13. Experimental Prototype

### 13.1 Experimental Setup

![Experimental Setup](Prototype/Prototype.png)

*Experimental testing of the Smart Office Energy
Management System using the ESP32 Master–Slave
architecture, external power supplies, LED lighting,
and DC fan.*

### 13.2 Lighting Activated

![Lighting ON](Prototype/Lighting_ON.png)

*Experimental operation with both LED bars illuminated
and the DC fan activated.*

### 13.3 Lighting Deactivated

![Lighting OFF](Prototype/Lighting_OFF.png)

*Automatic lighting control under high ambient
illumination, where both LED bars turn off while
the DC fan remains active.*

### 13.4 Fan Activated

![Fan ON](Prototype/Fan_ON.png)

*Automatic fan activation through the relay when
office occupancy is detected by the PIR sensor.*

### 13.5 Automatic Load Deactivation

![Loads OFF](Prototype/Loads_OFF.png)

*Automatic deactivation of the DC fan and LED lighting
after a period of inactivity.*

### 13.6 Occupied Office LCD

![LCD Occupied](Prototype/LCD_Occupied.png)

*I2C LCD displaying OFFICE OCCUPIED and AC: ON,
demonstrating system status monitoring through UART
communication.*

### 13.7 Unoccupied Office LCD

![LCD Empty](Prototype/LCD_Empty.png)

*I2C LCD displaying OFFICE EMPTY and ALL LOADS OFF,
indicating automatic load deactivation.*

## 14. Development Troubleshooting

Several hardware and firmware challenges were encountered
during project development.

### 14.1 Parallel LCD Corruption

The original parallel LCD experienced display corruption
during system integration.

Contrast, grounding, and power supply tests were
performed.

The final solution consisted of implementing a separate
Slave ESP32 and replacing the parallel LCD interface
with an I2C LCD.

### 14.2 USB Power Backfeeding

Unintended voltage was detected in the power circuit
while the ESP32 was connected through USB.

The affected supply path was isolated during programming.

External power supplies were adopted in the final design.

### 14.3 DHT22 Errors and Watchdog Resets

Temperature sensor readout errors and watchdog resets
were encountered during firmware development.

The DHT22 was removed from the final design to eliminate
the unstable peripheral from the control system.

The exact root cause of the watchdog resets has not
been confirmed.

### 14.4 LDR Saturation

The LDR initially experienced ADC saturation under
normal illumination conditions.

The calibration range was revised to:

    MIN_LIGHT = 1100
    MAX_LIGHT = 4095

This adjustment established the relative illumination
range used by the final PWM control algorithm.

### 14.5 Flyback Diode Overheating

The original 1N4007 diode experienced overheating
during fan operation.

The diode was replaced with a 1N5408.

Additional thermal testing under prolonged operation
remains pending.

### 14.6 Microcontroller Failure

A microcontroller unit was damaged during project
development.

The project continued using the remaining functional
hardware and the revised system architecture.

### 14.7 Troubleshooting Summary

| Issue | Implemented Solution |
|---|---|
| Parallel LCD Corruption | Separate Slave ESP32 and I2C LCD |
| USB Backfeeding | Supply path isolation |
| DHT22 Errors | Temperature sensor removal |
| Watchdog Resets | Firmware and hardware revisions; root cause unconfirmed |
| LDR Saturation | ADC recalibration |
| Flyback Diode Overheating | Replacement with 1N5408 |
| Power Supply Issues | External DC power supplies |

## 15. Electrical Safety

The prototype operates using low-voltage DC circuits.

The electrical design considers:

- Appropriate conductor sizing.
- Electrical insulation.
- Secure electrical terminals.
- Correct power supply ratings.
- Common signal ground references.
- Protection against inductive voltage transients.
- Isolation of affected supply paths during programming.
- Prevention of unintended power backfeeding.

These considerations support safe prototype operation
but do not constitute formal NEC certification.

## 16. Project Budget

All costs are expressed in United States dollars (USD).

| Component | Quantity | Unit Cost | Total Cost |
|---|---:|---:|---:|
| ESP32 WROOM DA | 2 | $5.70 | $11.40 |
| PIR, LDR, Breadboard, LCD, Fan, Resistors and Jumpers | 1 Set | $0.00 | $0.00 |
| 12 V LED Bars | 1 Set | $28.00 | $28.00 |
| D4184 MOSFET | 1 | $0.92 | $0.92 |
| 5 V Relay | 1 | $1.75 | $1.75 |
| External Power Supplies | 1 Set | $0.00 | $0.00 |
| PVC | 1 | $16.60 | $16.60 |
| Connection Box | 1 | $17.99 | $17.99 |
| **Estimated Total** | | | **$76.66** |

Components listed at zero cost were already owned
by one of the students and were used without
additional project expenditure.

## 17. Discussion of Results

The prototype successfully demonstrated occupancy-driven
load switching and relative-illumination PWM dimming
using a Master–Slave ESP32 architecture.

The system was developed despite substantial hardware
and firmware challenges, including LCD corruption,
USB backfeeding, watchdog resets, sensor saturation,
diode overheating, and microcontroller failure.

Architectural and electrical adjustments allowed the
remaining hardware to execute the core control
functions reliably during the reported tests.

The implementation demonstrated the application of:

- Embedded sensor acquisition.
- Periodic scheduling using millis().
- PWM-based electrical load control.
- Relay switching.
- UART message framing.
- Defensive data validation.
- I2C LCD visualization.
- Power isolation and signal integrity.
- Iterative engineering troubleshooting.

The project demonstrates functional automatic load
management. However, quantitative energy savings
have not yet been measured.

## 18. Future Improvements

### 18.1 Large-Scale Implementation

Expand the system from a single PVC prototype to
commercial offices, multi-room layouts, and
intelligent buildings.

### 18.2 Energy Savings Evaluation

Measure actual electrical power and energy consumption.

Compare conventional operation against automated
operation to quantify:

- Electrical energy savings.
- Percentage reduction in consumption.
- Operating cost reductions.

### 18.3 LCD Integration

Reimplement the original parallel LCD interface
with improved electrical stability and communication
reliability while preserving the Master–Slave
architecture.

### 18.4 Additional Technical Verification

- Verify the physical inactivity turn-off timing.
- Evaluate the thermal behavior of the 1N5408 diode.
- Investigate the root cause of previous watchdog resets.
- Evaluate long-term system stability.
- Improve power supply conditioning.
- Evaluate voltage regulation margins.

## 19. Conclusion

The Smart Office Energy Management System demonstrates
that a partitioned Master–Slave ESP32 architecture
can coordinate motion-based occupancy detection,
daylight-responsive PWM dimming, relay-controlled
fan switching, and local system monitoring.

The development process reinforced engineering
judgment related to signal integrity, power isolation,
defensive programming, and systematic troubleshooting.

Although quantitative energy savings, long-term
stability, and multi-room scalability remain open
areas for future development, the project establishes
a functional embedded foundation for practical
office energy management applications.

## 20. Source Code

The complete source code corresponds to Appendix A
of the final IEEE technical report.

### ESP32 Master Controller

[Master.ino](Source_Code/Master/Master.ino)

### ESP32 Slave Controller

[Slave.ino](Source_Code/Slave/Slave.ino)

## 21. Repository Structure

    Smart-Office-ESP32/
    |
    |-- README.md
    |
    |-- Source_Code/
    |   |-- Master/
    |   |   |-- Master.ino
    |   |-- Slave/
    |       |-- Slave.ino
    |
    |-- Flowcharts/
    |   |-- Master_Flowchart.png
    |   |-- Slave_Flowchart.png
    |
    |-- Hardware/
    |   |-- Circuit_Diagram.png
    |
    |-- Prototype/
    |   |-- Prototype.png
    |   |-- Lighting_ON.png
    |   |-- Lighting_OFF.png
    |   |-- Fan_ON.png
    |   |-- Loads_OFF.png
    |   |-- LCD_Occupied.png
    |   |-- LCD_Empty.png
    |
    |-- Documentation/
        |-- Final_Report.pdf
        |-- Final_Presentation.pdf

## 22. Project Documentation

- [Final IEEE Technical Report](Documentation/Final_Report.pdf)
- [Final Project Presentation](Documentation/Final_Presentation.pdf)
- [ESP32 Master Source Code](Source_Code/Master/Master.ino)
- [ESP32 Slave Source Code](Source_Code/Slave/Slave.ino)
- [Master Flowchart](Flowcharts/Master_Flowchart.png)
- [Slave Flowchart](Flowcharts/Slave_Flowchart.png)
- [Circuit Diagram](Hardware/Circuit_Diagram.png)

## 23. References

[1] D. Mera Romo, Microprocessors course materials, 2026.

[2] Espressif Systems, ESP32 Series Datasheet.

[3] Espressif Systems, Arduino-ESP32 API Documentation,
LEDC, UART, and I2C.

---

**Smart Office Energy Management System Using ESP32**

Universidad Ana G. Méndez — Gurabo Campus

Electrical Engineering Department

2026
## Final Project Documentation

- [IEEE Final Report](Documentation/Final_Report.pdf)
- [PowerPoint Presentation](Documentation/Final_Presentation.pptx)

## Project Resources

- [Master ESP32 Source Code](Source_Code/Master/Master.ino)
- [Slave ESP32 Source Code](Source_Code/Slave/Slave.ino)
- [System Flowcharts](Flowcharts/)
- [Hardware Documentation](Hardware/)
- [Prototype and Experimental Results](Prototype/)
