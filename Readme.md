### A gesture-controlled-car consisting of two parts:
    |
    |-- A Glove that detects motion
    |   |
    |   |--Repository Link: [(https://github.com/Divija2612/smart-glove-car)]
    |-- The car


### Car Components
    |
    |--Car Kit
    |   |
    |   |--acrylic board designed as a model car
    |   |--Dc Motors * 4
    |   |--wheels * 4 or wheels * 2
    |
    |--Male to Male Jumper wires
    |--Male to Female Jumper wires
    |--Battery Holder
    |--On-Off regular Switch
    |--Breadboard
    |
    |--Esp32
    |--L298N Motor Driver
    |--18650 Li-ion batteries * 2
    |--1000 microfarad Electrolytic capacitor 25V rating
    |--1N4007 Rectifier Diodes


### Connections

    ESP32 Pin (GPIO)   |   L298N Pin   |   Function                  |   Chassis Side
    GPIO 13            |   ENA         |   Left motor enable         |   Left side
    GPIO 12            |   IN1         |   Left motor forward        |   Left side
    GPIO 14            |   IN2         |   Left motor backward       |   Left side
    GPIO 25            |   ENB         |   Right motor enable        |   Right side
    GPIO 26            |   IN3         |   Right motor forward       |   Right side
    GPIO 27            |   IN4         |   Right motor backward      |   Right side
    GND                |   GND         |   Common ground             |   System-wide

##  Additional Connections
    |
    |--Battery:
    |   |-- +'ve or red wire
    |   |   |--> annode/non-stripped side of the diode
    |   |   |   |-->any terminal of on/off switch
    |   |   |   |   |-->other terminal of the switch
    |   |   |   |   |   |-->12V terminal of L298N
    |
    |
    |--Capactitor:
    |   |-- +'ve' terminal or longer leg
    |   |   |-->12V terminal of L298N
    |
    |   |-- -'ve' terminal or shorter leg or leg corresponding to '--' strip
    |   |   |--> GND terminal of L298N
    |
    |--Diodes:
    |   |--Annode/Unstripped side
    |   |   |-->Output n, n=1,2,3,4
    |   |
    |   |--Cathode/Stripped side
    |   |   |-->breadboard (connect in series)
    |   |   |   |--> GND (Connect a wire from the breadboard's series connection)
    |
    |--Motors:
    |   |--Left side pair
    |   |   |--Connect the alternate pair of wires from the motores together
    |   |   |   |--Example:
    |   |   |   |   |
    |   |   |   |   |   FRONT MOTOR | BACK MOTOR
    |   |   |   |   |   PIN1----        PIN1--->Wire1
    |   |   |   |   |           \
    |   |   |   |   |   PIN2     ------>PIN2--->Wire2
    |   |   |-- Connect the Wire1 and Wire2 to Output1 and Output2 of L298N
    |   |--Right side pair
    |   |   |--Similar to Left side
    |   |   |--Connect the wires to Output3 and Output4

### Tips:

**Capacitor (1000µF, 25V)**
- **Purpose**: Voltage stabilization and noise filtering
- **Why needed**: DC motors draw large current spikes when starting or changing direction, which can cause voltage fluctuations
- The capacitor smooths these voltage variations, preventing ESP32 resets or erratic behavior
- Placement: Across the 12V and GND pins of the L298N motor driver
- Acts as a temporary power reserve during current surges

**Diodes (1N4007 Rectifier)**
- **Purpose**: Back-EMF (Electromotive Force) protection
- **Why needed**: Without this the esp32 will get fried as when the motors stop there is a back EMF which leads to the components burnout

**MicroController Freeze**: THe motors require a lot of power to turn the car left or right so the two batteries are inadequete in terms of running the wifi, processing the signals from the glove as well as powering the motors in such cases. Hence this leads to the freeze of the microcontroller as well as the motors. A solution to this is using a powerbank connected to the esp32 alongside the two  batteries.

#### System Overview
The gesture-controlled car system operates as follows:

1. **Motion Detection (Glove)**
   - The smart glove detects hand gestures and motion patterns
   - Sensor data is processed and converted into directional commands
   - Commands are transmitted to the car via WiFi UDP protocol

2. **Communication Protocol**
   - Protocol: WiFi UDP (User Datagram Protocol)
   - Port: 4210
   - The car creates a WiFi access point (AP) named "RITHOBRATHO_CAR"
   - Password: "password123"
   - Command format: Single byte command (decimal value 1-8)

3. **Command Mapping**
   - Command 1: Move Forward
   - Command 2: Move Forward Right
   - Command 3: Turn Right
   - Command 4: Move Backward Right
   - Command 5: Move Backward
   - Command 6: Move Backward Left
   - Command 7: Turn Left
   - Command 8: Move Forward Left
   - Any other command: Stop Motors

4. **Motor Control Logic**
   - The ESP32 receives UDP commands on port 4210
   - Based on the command, GPIO pins send signals to the L298N motor driver
   - Each motor has an Enable pin (PWM) and two direction control pins
   - **Left Motor**: Enable (GPIO 13), Forward (GPIO 12), Backward (GPIO 14)
   - **Right Motor**: Enable (GPIO 25), Forward (GPIO 26), Backward (GPIO 27)
   - PWM values control motor speed (0-255 range)

5. **Motor Movement Execution**
   - Direction pins determine motor rotation direction (HIGH/LOW states)
   - Enable pins (PWM) control motor speed:
     - Forward/Backward: Speed = 200
     - Turning: Speed = 180
     - Diagonal movements: Differential speeds (150 vs 200)
   - The L298N motor driver amplifies signals to power the DC motors
   - Diodes protect the circuit from back-EMF

6. **Feedback**
   - Onboard LED (GPIO 2) indicates when the WiFi AP is active
   - Serial output shows received commands for debugging
   - Motors respond immediately to commands with minimal latency

#### Data Flow Sequence
```
Glove Motion Sensor 
   ↓
Motion Detection & Processing
   ↓
Convert to Command (1-8)
   ↓
WiFi UDP Transmission (Port 4210)
   ↓
ESP32 Receives Command
   ↓
GPIO Output Control
   ↓
L298N Motor Driver
   ↓
DC Motors Rotation
   ↓
Car Movement
```
![System Data Flow](WorkflowDiagram.png)

---

## Summary

This project implements a **gesture-controlled car** that combines two main systems:

1. **Smart Glove (Remote Control)**
   - Detects hand gestures and motion patterns
   - Transmits directional commands via WiFi UDP
   - Communicates to the car's access point

2. **Autonomous Car (Receiver & Actuator)**
   - ESP32 microcontroller acts as WiFi receiver
   - Processes incoming UDP commands (Port 4210)
   - Controls four DC motors via L298N motor driver
   - Supports 8 directional commands plus stop functionality

**Core Hardware Stack:**
- **Microcontroller**: ESP32 (WiFi AP, GPIO control)
- **Motor Driver**: L298N (4-channel, PWM-capable)
- **Motors**: 4x DC motors (left pair + right pair)
- **Power**: 2x 18650 Li-ion batteries + optional powerbank for stability
- **Protection**: 1N4007 diodes (back-EMF) + 1000µF capacitor (voltage stability)

**How It Works:**
```
User Gestures → Glove Sensors → WiFi Commands → ESP32 → GPIO Signals → L298N → Motor Rotation → Car Movement
```

**Key Features:**
- Real-time motion control via wireless protocol
- Independent left/right motor speed control for smooth turns
- PWM-based speed regulation (0-255 range)
- Onboard LED status indicator
- Serial debugging support

**Critical Design Considerations:**
- **Quadcopter Freeze**: High current demand from motors can cause microcontroller resets; solved by adding powerbank alongside batteries
- **Back-EMF Protection**: Diodes prevent voltage spikes when motors change direction
- **Power Stability**: Capacitor filters voltage fluctuations from motor startup surges

This modular design allows easy expansion for additional sensors, autonomous navigation, or obstacle avoidance features.
