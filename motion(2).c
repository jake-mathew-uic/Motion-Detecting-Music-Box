#include "motion.h"

// Pushbutton input state
typedef struct {
     Event *callback_event;
     uint32_t debouncing_delay;
     uint32_t pin_value;
     bool new_input;
    } MotionState;

    MotionState motion_sensor; // global no static
    static void MotionISR();




//Initialize the motion sensor: PC4 as a GPIO input.
void MotionInit()
{
    motion_sensor.callback_event = NULL;
    motion_sensor.pin_value = 0;
    motion_sensor.new_input = false;

    // Enable Port c peripheral
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOC);

    // configure PC4 as input pin (the sensor is an input device)
    GPIOPinTypeGPIOInput(GPIO_PORTC_BASE, GPIO_PIN_4);

    GPIOIntRegister(GPIO_PORTC_BASE, MotionISR);
    GPIOIntTypeSet(GPIO_PORTC_BASE, GPIO_PIN_4, GPIO_RISING_EDGE);
    IntPrioritySet(INT_GPIOC, 0);
    GPIOIntEnable(GPIO_PORTC_BASE, GPIO_PIN_4);
}


void MotionEventRegister(Event *callback_event)
{
    assert(EventInitialized(callback_event));
    motion_sensor.callback_event = callback_event;

}

bool MotionDetected()
{
    if (!motion_sensor.new_input)
        return false;
    motion_sensor.new_input = false;
    return true;

}

static void MotionISR()
{
    motion_sensor.pin_value = GPIOPinRead(GPIO_PORTC_BASE, GPIO_PIN_4);
    motion_sensor.new_input = true;

    if (motion_sensor.callback_event != NULL)
        EventSchedule(motion_sensor.callback_event, EventGetCurrentTime());

    GPIOIntClear(GPIO_PORTC_BASE, GPIO_PIN_4);
}




