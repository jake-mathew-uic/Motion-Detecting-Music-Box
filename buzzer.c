#include "buzzer.h"

/*
 * Initialize the buzzer signal pin.
 *
 * Lab 5 wiring:
 * Grove base port J17
 * Tiva C PC5
 */
void BuzzerInit(void)
{
    // Enable the clock for GPIO Port C.
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOC);

    // Wait until Port C is ready to be configured.
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOC))
    {
    }

    // Configure PC5 as a digital output.
    GPIOPinTypeGPIOOutput(GPIO_PORTC_BASE, GPIO_PIN_5);

    // Start with the buzzer signal off.
    BuzzerOff();
}
