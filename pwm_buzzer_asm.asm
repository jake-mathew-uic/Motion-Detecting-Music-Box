



; pwm_buzzer_asm.asm
; Assembly version of pwm_buzzer.c
;   void PwmBuzzerInit();
;   void PwmBuzzerSet(int pulse_period, int pulse_width);
; Buzzer: PC5, WT0CCP1, Wide Timer 0, sub-timer B
;
; Each 32-bit constant is loaded with MOVW (low 16 bits) + MOVT (high 16 bits).

        .thumb
        .text
        .align  2

; ---- Small constants ----
GPIO_PIN_5              .equ    0x00000020
TIMER_B                 .equ    0x0000ff00

; ---- TivaWare functions called from here ----
        .global SysCtlPeripheralEnable
        .global GPIOPinTypeTimer
        .global GPIOPinConfigure
        .global TimerConfigure
        .global TimerControlLevel
        .global TimerEnable
        .global TimerLoadSet
        .global TimerMatchSet

        .global PwmBuzzerInit
        .global PwmBuzzerSet

;---------------------------------------------------------------
; void PwmBuzzerInit()
;---------------------------------------------------------------
        .thumbfunc PwmBuzzerInit
PwmBuzzerInit:
        PUSH    {r4, lr}                    ; save lr (r4 keeps stack 8-byte aligned)

        MOVW    r0, #0x5c00                 ; r0 = SYSCTL_PERIPH_WTIMER0 (0xf0005c00)
        MOVT    r0, #0xf000
        BL      SysCtlPeripheralEnable      ; enable Wide Timer 0

        MOVW    r0, #0x0802                 ; r0 = SYSCTL_PERIPH_GPIOC (0xf0000802)
        MOVT    r0, #0xf000
        BL      SysCtlPeripheralEnable      ; enable GPIO Port C

        MOVW    r0, #0x6000                 ; r0 = GPIO_PORTC_BASE (0x40006000)
        MOVT    r0, #0x4000
        MOV     r1, #GPIO_PIN_5             ; r1 = pin PC5
        BL      GPIOPinTypeTimer            ; PC5 -> timer function

        MOVW    r0, #0x1407                 ; r0 = GPIO_PC5_WT0CCP1 (0x00021407)
        MOVT    r0, #0x0002
        BL      GPIOPinConfigure            ; select WT0CCP1 for PC5

        MOVW    r0, #0x6000                 ; r0 = WTIMER0_BASE (0x40036000)
        MOVT    r0, #0x4003
        MOVW    r1, #0x0a00                 ; r1 = SPLIT_PAIR | B_PWM (0x04000a00)
        MOVT    r1, #0x0400
        BL      TimerConfigure              ; split pair, sub-timer B = PWM

        MOVW    r0, #0x6000                 ; r0 = WTIMER0_BASE
        MOVT    r0, #0x4003
        MOVW    r1, #TIMER_B                ; r1 = TIMER_B
        MOV     r2, #1                      ; r2 = true (invert output)
        BL      TimerControlLevel

        MOVW    r0, #0x6000                 ; r0 = WTIMER0_BASE
        MOVT    r0, #0x4003
        MOVW    r1, #TIMER_B                ; r1 = TIMER_B
        BL      TimerEnable                 ; enable sub-timer B

        POP     {r4, pc}                    ; return

;---------------------------------------------------------------
; void PwmBuzzerSet(int pulse_period, int pulse_width)
;   r0 = pulse_period, r1 = pulse_width
;---------------------------------------------------------------
        .thumbfunc PwmBuzzerSet
PwmBuzzerSet:
        PUSH    {r4, r5, r6, lr}            ; r4-r6 survive the BL calls
        MOV     r4, r0                      ; r4 = period
        MOV     r5, r1                      ; r5 = pulse width
        MOVW    r6, #0x6000                 ; r6 = WTIMER0_BASE (0x40036000)
        MOVT    r6, #0x4003

        MOV     r0, r6                      ; TimerLoadSet(base, TIMER_B, period-1)
        MOVW    r1, #TIMER_B
        SUB     r2, r4, #1
        BL      TimerLoadSet

        MOV     r0, r6                      ; TimerMatchSet(base, TIMER_B, width-1)
        MOVW    r1, #TIMER_B
        SUB     r2, r5, #1
        BL      TimerMatchSet

        POP     {r4, r5, r6, pc}            ; return

        .align  4
        .end
