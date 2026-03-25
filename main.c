/**
 * @file main.c
 * @author fobbe
 * @date 2026-01-23
 * @brief Main function
 */

#include "animation.h"
#include "config.h"

#include <builtins.h>
#include <stdint.h>
#include <xc.h>

#define LENGTH(x)  (sizeof(x) / sizeof((x)[0]))

#define NUM_LEDS 72
#define NUM_PINS 9
#define LEDS_PER_ROW 8

typedef struct {
  volatile uint8_t *addr;
  uint8_t mask;
} RegisterOp;

typedef struct {
  uint8_t anode;
  uint8_t cathode;
  uint8_t on;
} LedConfig;

typedef struct {
  uint8_t anode;
  uint8_t cathode;
} LedMap;

const RegisterOp PIN_1_TRIS = {.addr = &TRISC, .mask = 0b11101111};
const RegisterOp PIN_1_LATCH = {.addr = &LATC, .mask = 1 << 4};

const RegisterOp PIN_2_TRIS = {.addr = &TRISC, .mask = 0b11110111};
const RegisterOp PIN_2_LATCH = {.addr = &LATC, .mask = 1 << 3};

const RegisterOp PIN_3_TRIS = {.addr = &TRISC, .mask = 0b10111111};
const RegisterOp PIN_3_LATCH = {.addr = &LATC, .mask = 1 << 6};

const RegisterOp PIN_4_TRIS = {.addr = &TRISC, .mask = 0b01111111};
const RegisterOp PIN_4_LATCH = {.addr = &LATC, .mask = 1 << 7};

const RegisterOp PIN_5_TRIS = {.addr = &TRISB, .mask = 0b01111111};
const RegisterOp PIN_5_LATCH = {.addr = &LATB, .mask = 1 << 7};

const RegisterOp PIN_6_TRIS = {.addr = &TRISB, .mask = 0b10111111};
const RegisterOp PIN_6_LATCH = {.addr = &LATB, .mask = 1 << 6};

const RegisterOp PIN_7_TRIS = {.addr = &TRISB, .mask = 0b11011111};
const RegisterOp PIN_7_LATCH = {.addr = &LATB, .mask = 1 << 5};

const RegisterOp PIN_8_TRIS = {.addr = &TRISB, .mask = 0b11101111};
const RegisterOp PIN_8_LATCH = {.addr = &LATB, .mask = 1 << 4};

const RegisterOp PIN_9_TRIS = {.addr = &TRISC, .mask = 0b11111011};
const RegisterOp PIN_9_LATCH = {.addr = &LATC, .mask = 1 << 2};

const RegisterOp *const LATCHES[NUM_PINS] = {
    &PIN_1_LATCH, &PIN_2_LATCH, &PIN_3_LATCH, &PIN_4_LATCH, &PIN_5_LATCH,
    &PIN_6_LATCH, &PIN_7_LATCH, &PIN_8_LATCH, &PIN_9_LATCH};

const RegisterOp *const TRIS[NUM_PINS] = {
    &PIN_1_TRIS, &PIN_2_TRIS, &PIN_3_TRIS, &PIN_4_TRIS, &PIN_5_TRIS,
    &PIN_6_TRIS, &PIN_7_TRIS, &PIN_8_TRIS, &PIN_9_TRIS};

const LedMap ledMap[NUM_LEDS] = {
    // {6, 8}, {8, 6}, {4, 6}, {6, 4}, {2, 4}, {4, 2}, {0, 2}, {2, 0}, {1, 0},
    // {6, 7}, {4, 8}, {8, 4}, {2, 6}, {6, 2}, {0, 4}, {4, 0}, {1, 2}, {2, 1},
    // {4, 7}, {7, 4}, {2, 8}, {8, 2}, {0, 6}, {6, 0}, {1, 4}, {4, 1}, {3, 2},
    // {4, 5}, {2, 7}, {7, 2}, {0, 8}, {8, 0}, {1, 6}, {6, 1}, {3, 4}, {4, 3},
    // {2, 5}, {5, 2}, {0, 7}, {7, 0}, {1, 8}, {8, 1}, {3, 6}, {6, 3}, {5, 4},
    // {2, 3}, {0, 5}, {5, 0}, {1, 7}, {7, 1}, {3, 8}, {8, 3}, {5, 6}, {6, 5},
    // {0, 3}, {3, 0}, {1, 5}, {5, 1}, {3, 7}, {7, 3}, {5, 8}, {8, 5}, {7, 6},
    // {0, 1}, {1, 3}, {3, 1}, {3, 5}, {5, 3}, {5, 7}, {7, 5}, {7, 8}, {8, 7}
    
    // {6, 8}, {6, 7}, {4, 7}, {4, 5}, {2, 5}, {2, 3}, {0, 3}, {0, 1},
    // {8, 6}, {4, 8}, {7, 4}, {2, 7}, {5, 2}, {0, 5}, {3, 0}, {1, 3},
    // {4, 6}, {8, 4}, {2, 8}, {7, 2}, {0, 7}, {5, 0}, {1, 5}, {3, 1},
    // {6, 4}, {2, 6}, {8, 2}, {0, 8}, {7, 0}, {1, 7}, {5, 1}, {3, 5},
    // {2, 4}, {6, 2}, {0, 6}, {8, 0}, {1, 8}, {7, 1}, {3, 7}, {5, 3},
    // {4, 2}, {0, 4}, {6, 0}, {1, 6}, {8, 1}, {3, 8}, {7, 3}, {5, 7},
    // {0, 2}, {4, 0}, {1, 4}, {6, 1}, {3, 6}, {8, 3}, {5, 8}, {7, 5},
    // {2, 0}, {1, 2}, {4, 1}, {3, 4}, {6, 3}, {5, 6}, {8, 5}, {7, 8},
    // {1, 0}, {2, 1}, {3, 2}, {4, 3}, {5, 4}, {6, 5}, {7, 6}, {8, 7}
    
    {7, 8}, {6, 7}, {5, 6}, {4, 5}, {3, 4}, {2, 3}, {1, 2}, {0, 1},
    {8, 7}, {5, 8}, {6, 5}, {3, 6}, {4, 3}, {1, 4}, {2, 1}, {0, 2},
    {5, 7}, {8, 5}, {3, 8}, {6, 3}, {1, 6}, {4, 1}, {0, 4}, {2, 0},
    {7, 5}, {3, 7}, {8, 3}, {1, 8}, {6, 1}, {0, 6}, {4, 0}, {2, 4},
    {3, 5}, {7, 3}, {1, 7}, {8, 1}, {0, 8}, {6, 0}, {2, 6}, {4, 2},
    {5, 3}, {1, 5}, {7, 1}, {0, 7}, {8, 0}, {2, 8}, {6, 2}, {4, 6},
    {1, 3}, {5, 1}, {0, 5}, {7, 0}, {2, 7}, {8, 2}, {4, 8}, {6, 4},
    {3, 1}, {0, 3}, {5, 0}, {2, 5}, {7, 2}, {4, 7}, {8, 4}, {6, 8},
    {1, 0}, {3, 0}, {3, 2}, {5, 2}, {5, 4}, {7, 4}, {7, 6}, {8, 6}
  };

volatile uint8_t numFrames = 1;
volatile const Animation_t *currentAnim = &ALL_ON_ANIM;

volatile uint8_t isrLedCounter = 0;
volatile uint8_t frameIndex = 0;
volatile uint8_t frameTick = 0;

void __interrupt(irq(TMR0)) ISR_Handler(void) {
  PIR3bits.TMR0IF = 0;

  // alles aus
  TRISC = 0b11011100;
  TRISB = 0b11110000;
  LATC = 0;
  LATB = 0;

  uint8_t led = isrLedCounter;

  uint8_t row = led / LEDS_PER_ROW;
  uint8_t bit = led % LEDS_PER_ROW;

  uint8_t rowByte = (*currentAnim)[frameIndex][row];

  if (rowByte & (1 << bit)) {
    LedMap m = ledMap[led];

    *(LATCHES[m.anode]->addr) |= LATCHES[m.anode]->mask;
    *(TRIS[m.anode]->addr) &= TRIS[m.anode]->mask;
    *(TRIS[m.cathode]->addr) &= TRIS[m.cathode]->mask;
  }

  if (++isrLedCounter >= NUM_LEDS) {
    isrLedCounter = 0;
    if (++frameTick >= 8) {
      frameTick = 0;
      frameIndex = (frameIndex + 1) % numFrames;
    }
  }
}

void setAnimation(const AnimationData_t *anim) {
  INTCON0bits.GIE = 0;
  currentAnim = anim->animation;
  numFrames = anim->length;

  isrLedCounter = 0;
  frameTick = 0;
  frameIndex = 0;

  INTCON0bits.GIE = 1;
}

int main() {
  ANSELC = 0b00100011;
  ANSELB = 0b00001111;

  ANSELAbits.ANSELA4 = 0;
  TRISAbits.TRISA4 = 0;
  LATAbits.LATA4 = 0;

  T0CON0bits.EN = 1;
  T0CON1bits.CS = 0b010;    // FOSC/4 = 16MHz
  T0CON1bits.CKPS = 0b0011; // 1:4 Prescaler = 4MHz
  PIE3bits.TMR0IE = 1;
  INTCON0bits.GIE = 1;

  uint8_t animationIndex = 0;
  AnimationData_t const *animations[] = {
    &ALL_ON,
    &STRIPES,
    &STRIPES_AND_BACK,
    &SPARKLES,
    &METEOR,
    &MERRY_GO_ROUND,
  };

  while (1) {
    __delay_ms(3000);
    setAnimation(animations[animationIndex]);
    animationIndex = (animationIndex + 1) % 6;
  }
}
