#ifndef __CONFIG_H
#define __CONFIG_H

// PIC18F16Q40 Configuration Bit Settings

// CONFIG1
#pragma config FEXTOSC = OFF    // External Oscillator Selection (Oscillator not enabled)
#pragma config RSTOSC = HFINTOSC_64MHZ // Reset Oscillator Selection (HFINTOSC with HFFRQ = 64 MHz and CDIV = 1:1)

#define _XTAL_FREQ 64000000

// CONFIG2
#pragma config CLKOUTEN = OFF   // Clock out Enable (CLKOUT function is disabled)
#pragma config PR1WAY = ON      // PRLOCKED One-Way Set Enable (PRLOCKED bit can be cleared and set only once)
#pragma config CSWEN = ON       // Clock Switch Enable (Writing to NOSC and NDIV is allowed)
#pragma config FCMEN = ON       // Fail-Safe Clock Monitor Enable (Fail-Safe Clock Monitor enabled)

// CONFIG3
#pragma config MCLRE = EXTMCLR  // MCLR Enable (If LVP = 0, MCLR pin is MCLR; If LVP = 1, RE3 pin function is MCLR )
#pragma config PWRTS = PWRT_OFF // Power-up timer selection bits (PWRT is disabled)
#pragma config MVECEN = ON      // Multi-vector enable bit (Multi-vector enabled, Vector table used for interrupts)
#pragma config IVT1WAY = ON     // IVTLOCK bit One-way set enable bit (IVTLOCKED bit can be cleared and set only once)
#pragma config LPBOREN = OFF    // Low Power BOR Enable bit (Low-Power BOR disabled)
#pragma config BOREN = SBORDIS  // Brown-out Reset Enable (Brown-out Reset enabled , SBOREN bit is ignored)

// CONFIG4
#pragma config BORV = VBOR_1P9  // Brown-out Reset Voltage Selection (Brown-out Reset Voltage (VBOR) set to 1.9V)
#pragma config ZCD = OFF        // ZCD Disable (ZCD module is disabled. ZCD can be enabled by setting the ZCDSEN bit of ZCDCON)
#pragma config PPS1WAY = ON     // PPSLOCK bit One-Way Set Enable (PPSLOCKED bit can be cleared and set only once)
#pragma config STVREN = ON      // Stack Full/Underflow Reset Enable (Stack full/underflow will cause Reset)
#pragma config LVP = ON         // Low Voltage Programming Enable (Low-voltage programming enabled. MCLR/VPP pin function is MCLR. MCLRE configuration bit is ignored)
#pragma config XINST = OFF      // Extended Instruction Set Enable (Extended Instruction Set and Indexed Addressing Mode disabled)

// CONFIG5
#pragma config WDTE = OFF       // WDT Operating Mode (WDT Disabled)
#pragma config WDTCPS = WDTCPS_31// WDT Period Select (Divider ratio 1:65536; software control of WDTPS)
#pragma config WDTCWS = WDTCWS_7// WDT Window Select (window always open (100%); software control; keyed access not required)

#endif // __CONFIG_H