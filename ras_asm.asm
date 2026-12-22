
; ras_asm.asm
; Lab 6, ECE 266, fall 2026
;
; Assembly code for the rotary angle sensor ISR
;
; Based on the temperature sensor starter code
; created by Zhao Zhang
;

        ; To include names declared in C
        .cdecls "ras.h"

        .text

        ; Declare a pointer to hold the address of ras.
        ;
        ; The structure of ras is declared as follows:
        ; typedef struct {
        ;     Event *callback_event;
        ;     uint32_t raw_data;
        ;     bool new_input;
        ; } RasState;

        .ref ras
_ras    .field ras

        ; Declare a pointer to hold ADC0_BASE
_ADC0_BASE      .field ADC0_BASE

;************************************************************
; ISR for reading rotary angle sensor data.
; It is called when ADC conversion is done.
;************************************************************
        .global RasISR
RasISR
        .asmfunc
        push    {r4, lr}

        ; Read the ADC data
        ; call ADCSequenceDataGet(ADC0_BASE, 1,
        ;                       &ras.raw_data);

        LDR     r0, _ADC0_BASE
        MOV     r1, #1
        LDR     r2, _ras
        ADD     r2, #4
        BL      ADCSequenceDataGet

        ; Set the flag for new data ready
        ; ras.new_input = true;

        LDR     r0, _ras
        MOV     r1, #true
        STRB    r1, [r0, #8]

        ; Schedule a data processing event
        ; call EventSchedule(ras.callback_event,
        ;                    EventGetCurrentTime());

        BL      EventGetCurrentTime
        MOV     r1, r0
        LDR     r0, _ras
        LDR     r0, [r0]
        BL      EventSchedule

        ; IMPORTANT: Clear the interrupt flag
        ; call ADCIntClear(ADC0_BASE, 1);

        LDR     r0, _ADC0_BASE
        MOV     r1, #1
        BL      ADCIntClear

        pop     {r4, pc}
        .endasmfunc


