;******************************************************************************
; buzzer_asm.asm
;
; Buzzer signal control for the Motion Detection Music Box.
;
; Signal pin: PC5
; Grove base port: J17
;******************************************************************************

        .cdecls "buzzer.h"

        .text

; Store the Port C base address in program memory.
_GPIO_PORTC_BASE     .field  GPIO_PORTC_BASE

;******************************************************************************
; void BuzzerOn(void)
;
; Drive PC5 high:
; GPIOPinWrite(GPIO_PORTC_BASE, GPIO_PIN_5, GPIO_PIN_5)
;******************************************************************************
        .global BuzzerOn
        .asmfunc

BuzzerOn
        PUSH    {r4, lr}

        LDR     r0, _GPIO_PORTC_BASE
        MOV     r1, #GPIO_PIN_5
        MOV     r2, #GPIO_PIN_5
        BL      GPIOPinWrite

        POP     {r4, pc}

        .endasmfunc

;******************************************************************************
; void BuzzerOff(void)
;
; Drive PC5 low:
; GPIOPinWrite(GPIO_PORTC_BASE, GPIO_PIN_5, 0)
;******************************************************************************
        .global BuzzerOff
        .asmfunc

BuzzerOff
        PUSH    {r4, lr}

        LDR     r0, _GPIO_PORTC_BASE
        MOV     r1, #GPIO_PIN_5
        MOV     r2, #0
        BL      GPIOPinWrite

        POP     {r4, pc}

        .endasmfunc
