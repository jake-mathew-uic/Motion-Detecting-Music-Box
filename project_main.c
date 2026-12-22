#include "launchpad.h"
#include "motion.h"
#include "ras.h"
#include "pwm_buzzer.h"

typedef struct { int period; int duration_ms; } Note;
static const Note song1[] = {{191110,300},{170265,300},{151685,300},{191110,300},{191110,300},{170265,300},{151685,300},{191110,500}};
static const Note song2[] = {{127551,300},{151685,300},{151685,300},{143172,300},{170265,300},{170265,300},{191110,600}};
static Event motion_event, button_event, knob_event, adc_event, note_event;
static int selected_song = 0, playing_song = 0, note_index = 0, duty = 3;
static bool playing = false;

/* Disable PWM and return PC5 to a low GPIO output for silence. */
static void Silence(void)
{
    TimerDisable(WTIMER0_BASE, TIMER_B);
    GPIOPinTypeGPIOOutput(GPIO_PORTC_BASE, GPIO_PIN_5);
    GPIOPinWrite(GPIO_PORTC_BASE, GPIO_PIN_5, 0);
}
static void Tone(int period)
{
    TimerDisable(WTIMER0_BASE, TIMER_B);
    GPIOPinConfigure(GPIO_PC5_WT0CCP1);
    GPIOPinTypeTimer(GPIO_PORTC_BASE, GPIO_PIN_5);
    PwmBuzzerSet(period, (period / 100) * duty);
    TimerEnable(WTIMER0_BASE, TIMER_B);
}
static void NextNote(Event *event)
{
    const Note *song = playing_song ? song2 : song1;
    int count = playing_song ? sizeof(song2)/sizeof(song2[0]) : sizeof(song1)/sizeof(song1[0]);
    if (note_index >= count) {
        Silence(); playing = false; LedTurnOnOff(false, false, false); return;
    }
    Tone(song[note_index].period);
    EventScheduleAfter(event, song[note_index].duration_ms);
    ++note_index;
}
static void MotionCheck(Event *event)
{
    (void) event;
    if (!MotionDetected() || playing) return;
    playing = true; playing_song = selected_song; note_index = 0;
    LedTurnOnOff(true, false, false);
    EventSchedule(&note_event, EventGetCurrentTime());
}
static void CheckButton(Event *event)
{
    int button = PushButtonRead(); (void) event;
    if (button == 1) selected_song = 0;
    if (button == 2) selected_song = 1;
    if (button) uprintf("Song %d selected\n\r", selected_song + 1);
}
static void SampleKnob(Event *event)
{
    RasTriggerReading();
    EventScheduleAfter(event, 100);
}
static void KnobReady(Event *event)
{
    int angle; (void) event;
    if (!RasDataReady()) return;
    angle = RasDataRead();
    duty = 1 + angle * 9 / 180;
    if (playing && note_index > 0) {
        const Note *song = playing_song ? song2 : song1;
        Tone(song[note_index - 1].period);
    }
}
int main(void)
{
    LaunchPadInit();
    EventInit(&motion_event, MotionCheck); EventInit(&button_event, CheckButton);
    EventInit(&knob_event, SampleKnob); EventInit(&adc_event, KnobReady);
    EventInit(&note_event, NextNote);
    MotionInit(); MotionEventRegister(&motion_event);
    PushButtonEventRegister(&button_event);
    RasInit(); RasEventRegister(&adc_event);
    PwmBuzzerInit(); Silence();
    EventSchedule(&knob_event, EventGetCurrentTime() + 100);
    uprintf("Music box ready: SW1 song 1, SW2 song 2\n\r");
    while (true) { EventProcess(); EventWait(); }
}
