
/*
 * ras.h: ECE 266 Lab 6, fall 2026
 *
 * Rotary angle sensor module
 *
 * Based on the temperature sensor starter code
 * created by Zhao Zhang
 */

#ifndef RAS_H_
#define RAS_H_

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <inc/hw_memmap.h>
#include <inc/hw_ints.h>
#include <driverlib/sysctl.h>
#include <driverlib/interrupt.h>
#include <driverlib/adc.h>
#include <driverlib/gpio.h>
#include "launchpad.h"

// Initialize ADC to use the rotary angle sensor
void RasInit();

// Trigger rotary angle sensor reading
void RasTriggerReading();

// Check if any new reading is ready
bool RasDataReady();

// Return rotary angle sensor reading in degrees
int RasDataRead();

// Set callback event for rotary angle sensor ISR
void RasEventRegister(Event *event);

// The ISR function
void RasISR();

#endif /* RAS_H_ */
