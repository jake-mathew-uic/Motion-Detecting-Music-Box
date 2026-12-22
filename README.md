
# Motion-Detecting Music Box

An embedded systems project developed using C and ARM Assembly on the Texas Instruments Tiva C LaunchPad (TM4C123GH6PM). The system detects motion to trigger music playback, supports multiple songs (combinations of sounds produced by the buzzer), and allows users to adjust buzzer volume using a rotary angle sensor.

**University:** University of Illinois Chicago
**Course:** ECE 266 – Introduction to Embedded Systems  
**Completed:** Fall 2026  
**Project Type:** Collaborative Final Project

## Features

- Motion-activated music playback using a PIR sensor.
- Two selectable melodies controlled by push buttons.
- Adjustable buzzer volume using pulse-width modulation (PWM).
- Analog sensor readings using a 12-bit ADC.
- Interrupt-driven motion detection and sensor processing.
- Event-driven music playback.
- LED playback indicator.
- UART status messages.

## Technologies Used

- C
- ARM Thumb Assembly
- ARM Cortex-M4
- Code Composer Studio (CCS)
- TivaWare DriverLib
- GPIO, ADC, PWM, and UART
- Hardware timers and interrupts
- Git and GitHub

## Hardware Components

| Component | Purpose |
|---|---|
| Tiva C LaunchPad (TM4C123GH6PM) | Microcontroller |
| PIR Motion Sensor | Detects movement |
| Buzzer | Produces musical notes |
| Rotary Angle Sensor | Adjusts volume |
| Push Buttons | Select between melodies |
| Onboard LED | Indicates music playback |

## How It Works

1. The PIR sensor detects motion and triggers a GPIO interrupt.
2. The microcontroller begins playing the selected melody.
3. Hardware timers generate PWM signals to produce musical notes.
4. The rotary angle sensor is sampled using the ADC every 100 milliseconds.
5. The PWM duty cycle is adjusted according to the sensor reading.
6. The event scheduler controls note durations and playback.
7. The buzzer stops when the melody finishes.

## Pin Configuration

| Component | Pin / Peripheral |
|---|---|
| PIR Motion Sensor | PC4 – GPIO |
| Buzzer | PC5 – Wide Timer 0B PWM |
| Rotary Angle Sensor | PD0 – ADC0, AIN7 |
| Song Selection | SW1 and SW2 |
| Playback Indicator | Onboard Red LED |

## Controls

| Input | Function |
|---|---|
| Motion Detection | Triggers music playback |
| SW1 | Selects melody 1 |
| SW2 | Selects melody 2 |
| Rotary Angle Sensor | Adjusts volume |

## Source Code Overview

| File | Description |
|---|---|
| `project_main.c` | Main application logic and music playback |
| `motion(2).c` and `motion.h` | Motion sensor and interrupt handling |
| `ras.c` and `ras.h` | Rotary angle sensor and ADC configuration |
| `ras_asm.asm` | ADC interrupt service routine in assembly |
| `pwm_buzzer_asm.asm` | PWM configuration and buzzer control |
| `pwm_buzzer.h` | PWM function declarations |
| `buzzer.c`, `buzzer.h`, and `buzzer_asm.asm` | Basic buzzer driver |
| `.ccsproject`, `.cproject`, and `.project` | Code Composer Studio configuration |

## Running the Project

### Requirements

- Texas Instruments Code Composer Studio
- TivaWare C Series DriverLib
- ECE 266 LaunchPad utility library (`Util`)
- Tiva C LaunchPad and associated hardware

### Setup

1. Clone or download this repository.
2. Import the project into Code Composer Studio.
3. Configure the required TivaWare and course utility library dependencies.
4. Connect the hardware according to the pin configuration.
5. Build the project and flash the microcontroller.
6. Trigger the motion sensor to activate playback.

A fresh-clone build has not yet been independently verified.

## Engineering Concepts Applied

- Embedded firmware development
- Hardware and software integration
- Interrupt service routines
- Analog-to-digital conversion
- Pulse-width modulation
- Event-driven programming
- Peripheral configuration
- Hardware debugging
- Integration of C and Assembly

## Future Improvements

- Implement complete volume mute functionality.
- Improve motion-trigger reliability after melody selection.
- Expand the available melody library.
- Conduct additional hardware testing.

## Contributors

- Jake Mathew
- Nakshatra Bhatt

Developed collaboratively as an ECE 266 final project
at the University of Illinois Chicago.
