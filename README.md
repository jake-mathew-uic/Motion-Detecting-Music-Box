# Motion-Detecting-Music-Box
Motion-activated music system developed using C, ARM Assembly and the Tiva C microcontroller.
Motion-Detecting Music Box
An embedded systems project developed using C and ARM Thumb assembly on the Texas Instruments Tiva C LaunchPad (TM4C123GH6PM). The device uses a passive infrared (PIR) motion sensor to trigger music playback, push buttons to select between two melodies, and a rotary angle sensor to adjust buzzer output.

Course: ECE 266 – Introduction to Embedded Systems, University of Illinois Chicago
Completed: Fall 2026
Project type: Group final project
Features
- Motion-triggered playback using a GPIO rising-edge interrupt.
- Two selectable melodies, controlled by push buttons.
- Adjustable buzzer output using a rotary angle sensor and pulse-width modulation (PWM).
- Event-driven note sequencing and sensor sampling.
- Onboard LED indication during playback.
- UART status messages for song selection and debugging.
Hardware and Software
Hardware	Software / Tools
TI Tiva C LaunchPad (TM4C123GH6PM, ARM Cortex-M4)	C
PIR motion sensor	ARM Thumb assembly
PWM-driven buzzer	TI Code Composer Studio
Rotary angle sensor	TivaWare C Series DriverLib
Onboard push buttons and RGB LED	ECE 266 event and LaunchPad utility library
Sensor interface and connecting wires	Git / GitHub
System Design
The firmware uses an event-driven architecture to coordinate motion detection, sensor readings, user input, and audio output.
1. The PIR sensor triggers a GPIO interrupt when motion is detected.
2. A scheduled callback starts the selected melody if playback is not already active.
3. A hardware timer generates PWM signals to play notes on the buzzer. The timer period determines the note frequency.
4. The rotary angle sensor is sampled every 100 ms using a 12-bit ADC. Its reading is mapped to the PWM duty cycle.
5. The event scheduler advances through the melody based on each note's duration.
6. At the end of the melody, PWM is disabled and the playback indicator turns off.
Peripheral Configuration
Component	Microcontroller resource
PIR motion sensor	PC4 – GPIO input with rising-edge interrupt
Buzzer	PC5 – WT0CCP1, Wide Timer 0B PWM
Rotary angle sensor	PD0 – AIN7, ADC0 sample sequencer 1
Song selection	LaunchPad switches SW1 and SW2
Playback indicator	LaunchPad RGB LED (red)
Source Code
File	Purpose
project_main.c	Application logic, melody definitions, event callbacks, and playback control
motion(2).c, motion.h	PIR sensor configuration and interrupt handling
ras.c, ras.h, ras_asm.asm	Rotary angle sensor, ADC configuration, and assembly interrupt service routine
pwm_buzzer.h, pwm_buzzer_asm.asm	Assembly routines for timer-based PWM generation
buzzer.c, buzzer.h, buzzer_asm.asm	Basic buzzer driver retained from earlier development
tm4c123gh6pm.cmd, tm4c123gh6pm_startup_ccs.c	MCU linker configuration and startup code
Build and Run
Prerequisites
- TI Code Composer Studio (original project configuration: CCS 12.8.0).
- TI ARM compiler 20.2.7.LTS, or a compatible toolchain.
- TivaWare C Series 2.2.0.295, including DriverLib.
- The ECE 266 Util project, which provides launchpad.h, event scheduling, and board support.
- Tiva C LaunchPad and the hardware listed above.
Instructions
1. Clone or download this repository.
2. Import the project into Code Composer Studio.
3. Import and build the ECE 266 Util project in the same workspace.
4. Verify the compiler include paths and linker library paths for TivaWare and Util.lib. Adjust the original local installation paths if necessary.
5. Connect the sensors and buzzer according to the peripheral configuration above, using the appropriate power and ground connections for each module.
6. Build the MusicBox project and load the firmware onto the LaunchPad through the debugger.
7. Run the program and trigger the motion sensor.
The course utility library is required for a complete build and may need to be obtained separately. A fresh-clone build has not yet been verified.
Controls
Input	Function
Motion sensor	Starts the selected melody
SW1	Selects melody 1
SW2	Selects melody 2
Rotary angle sensor	Adjusts buzzer output level
Red LED	Indicates playback
Project Status and Future Improvements
This is a course-project prototype. The volume control uses a nonzero PWM duty cycle during playback, so the rotary control does not provide a full mute. Further hardware testing would help validate motion triggering after melody changes.

Potential improvements include full mute control, more robust motion-trigger handling, additional melodies, and hardware integration testing.
Acknowledgments
Developed as a collaborative ECE 266 final project at the University of Illinois Chicago. The project builds on course-provided lab code and utility libraries, including rotary sensor code adapted from temperature sensor starter code by Professor Zhao Zhang.
