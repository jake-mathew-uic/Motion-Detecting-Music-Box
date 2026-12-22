#ifndef BUZZER_H_
#define BUZZER_H_

#include <stdint.h>
#include <stdbool.h>

#include <inc/hw_memmap.h>
#include <inc/hw_gpio.h>
#include <driverlib/sysctl.h>
#include <driverlib/gpio.h>

// Set up the buzzer signal pin.
void BuzzerInit(void);

// Drive the buzzer signal pin high.
void BuzzerOn(void);

// Drive the buzzer signal pin low.
void BuzzerOff(void);

#endif /* BUZZER_H_ */
