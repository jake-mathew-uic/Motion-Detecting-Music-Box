/*
 * pwm_buzzer.h: PWM buzzer functions
 */

#ifndef PWM_BUZZER_H_
#define PWM_BUZZER_H_

#include <stdbool.h>
#include <stdint.h>
#include <inc/hw_memmap.h>
#include <inc/hw_timer.h>
#include <driverlib/sysctl.h>
#include <driverlib/gpio.h>
#include <driverlib/pin_map.h>
#include <driverlib/timer.h>

/*
 * Initialize the timer PWM function connected to the buzzer
 * (PC5, WT0CCP1, Wide Timer 0, sub-timer B).
 */
void PwmBuzzerInit();

/*
 * Set the PWM period and pulse width (both in CPU clock cycles) of the buzzer.
 */
void PwmBuzzerSet(int pulse_period, int pulse_width);

#endif /* PWM_BUZZER_H_ */
