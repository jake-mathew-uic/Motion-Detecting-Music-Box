
/*
 * ras.c: ECE 266 Lab 6, fall 2026
 *
 * Rotary angle sensor module
 *
 * Based on the temperature sensor starter code
 * created by Zhao Zhang
 */

#include "ras.h"

/*
 * Global declarations
 */

// Rotary angle sensor reading states
typedef struct {
    Event *callback_event;      // Callback event for data processing
    uint32_t raw_data;          // Raw reading from the ADC
    bool new_input;             // If any new data input is ready
} RasState;

RasState ras;

/*
 * Initialize ADC to use the rotary angle sensor
 *
 * Resources: ADC0, sequence #1, ADC channel AIN7
 * Configurations: processor trigger, interrupt enabled,
 * use step 0 only
 */
void RasInit()
{
    // Initialize sensor state in memory
    ras.callback_event = NULL;
    ras.raw_data = 0;
    ras.new_input = false;

    // Enable the ADC0 peripheral
    SysCtlPeripheralEnable(SYSCTL_PERIPH_ADC0);

    // Enable GPIO Port D for the rotary angle sensor
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOD);

    // Configure PD0 as analog input (AIN7)
    GPIOPinTypeADC(GPIO_PORTD_BASE, GPIO_PIN_0);

    // Configure ADC0's sequencer #1
    ADCSequenceConfigure(ADC0_BASE, 1 /* sequencer */,
                         ADC_TRIGGER_PROCESSOR, 1 /* priority */);

    // Configure step 0 of sequencer 1 to use channel AIN7,
    // with interrupt enable, as the end of the sequence
    ADCSequenceStepConfigure(ADC0_BASE, 1 /* sequencer */, 0 /* step */,
                             ADC_CTL_CH7 | ADC_CTL_IE | ADC_CTL_END);

    // Configure the interrupt system for rotary angle sensor
    ADCIntRegister(ADC0_BASE, 1 /* sequencer */, RasISR);
    ADCIntEnable(ADC0_BASE, 1 /* sequencer */);

    // Enable ADC0, sequencer 1
    ADCSequenceEnable(ADC0_BASE, 1 /* sequencer */);
}

/*
 * Trigger rotary angle sensor reading
 */
void RasTriggerReading()
{
    // Trigger the sampling
    ADCProcessorTrigger(ADC0_BASE, 1 /* sequencer */);
}

/*
 * Check if any new data is ready
 */
bool RasDataReady()
{
    return ras.new_input;
}

/*
 * Read the current input from the rotary angle sensor
 */

int RasDataRead()
{
    // Convert the 12-bit ADC reading (0-4095)
    // to an angle between 0 and 180 degrees
    int angle = 180 - (int)(ras.raw_data * 180 / 4095);

    // Make sure the angle does not exceed 180 degrees
    if (angle > 180) {
        angle = 180;
    }

    // Reset new data ready flag and return the angle
    ras.new_input = false;
    return angle;
}


/*
 * Set callback event for rotary angle sensor ISR
 */
void RasEventRegister(Event *event)
{
    ras.callback_event = event;
}
