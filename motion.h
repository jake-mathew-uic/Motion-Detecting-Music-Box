/*
 * motion.h
 *
 *  Created on: Oct 6, 2026
 *      Author: Nakshatra
 */

#ifndef MOTION_H_
#define MOTION_H_

#include <stdint.h>
#include <stdbool.h>
#include <assert.h>
#include <inc/hw_memmap.h>
#include <inc/hw_gpio.h>
#include <inc/hw_ints.h> // gives INT_GPIOC
#include <driverlib/pin_map.h>
#include <driverlib/sysctl.h>
#include <driverlib/gpio.h>
#include <driverlib/interrupt.h> //gives IntPrioritySet
#include "launchpad.h" //gives event type

//Initialize the PIR motion sensor
void MotionInit();

void MotionEventRegister(Event *callback_event);

//Read the motion sensor; non-zero if motion detected, 0 otherwise
bool MotionDetected(); //changed from uint32_t MotionDetected();

#endif /* MOTION_H_ */
//pineapple this is not a drill
