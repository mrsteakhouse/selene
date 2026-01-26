/**
 * @file main.c
 * @author fobbe
 * @date 2026-01-23
 * @brief Main function
 */

#include "animation.h"
#include "config.h"

#include <stdint.h>
#include <xc.h>

#define NUM_LEDS 56
#define NUM_PINS 9
#define LEDS_PER_ROW 8
#define ROWS 7

typedef struct {
    uint8_t anode;
    uint8_t cathode;
} LedMap;

typedef struct {
    volatile uint8_t *address;
    uint8_t value;
} RegOp;

typedef struct {
    RegOp set;
    RegOp clear;
} FrameBuffer;

const LedMap ledMap[NUM_PINS] = {
    {0, 1}
};

const FrameBuffer bufferA[LEDS_PER_ROW];
const FrameBuffer bufferB[LEDS_PER_ROW];

int rowIndex = 0;
int planeIndex = 0;
int frameIndex = 0;

int main() {
    ANSELAbits.ANSELA4 = 0;
    TRISAbits.TRISA4 = 0;
    LATAbits.LATA4 = 0;

    ANSELCbits.ANSELC4 = 0;
    ANSELCbits.ANSELC3 = 0;
    TRISCbits.TRISC4 = 0;
    TRISCbits.TRISC3 = 0;
    LATCbits.LATC3 = 0;
    LATCbits.LATC4 = 1;

    while(1) {
        LATAbits.LATA4 = !LATAbits.LATA4;

        LATCbits.LATC3 = !LATCbits.LATC3;
        LATCbits.LATC4 = !LATCbits.LATC4;
        __delay_ms(500);
    }
}
