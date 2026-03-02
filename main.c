#include "tm4c123gh6pm.h"
#include <stdint.h>

#define BASE 0x40000000
#define ALIAS(BASE, offset, bit) *((volatile uint32_t*)(base)+(offset*32)+(bit*4))

#define RED     0x10 // 0b00010000 4th bit
#define YELLOW  0x20 // 0b00100000 5th bit
#define BLUE    0x40 // 0b01000000 6th bit
#define GREEN   0x80 // 0b10000000 7th bit
#define SW1     0x01 // 0b00000001 0th bit
#define SW2     0x02 // 0b00000010 1st bit

int main(void)
{
    void initSystemClockTo40Mhz();
    _delay_cycles(3);
    SYSCTL_RCGCGPIO_R = 0x04;   // enable clock for port C
    _delay_cycles(3);
    SYSCTL_RCGCGPIO_R = 0x08;   // enable clock for port D
    _delay_cycles(3);

    GPIO_PORTC_DEN_R |= 0xF0;
//    GPIO_PORTD_DEN_R |= 0x06;

    GPIO_PORTC_DIR_R |= 0xf0;   // enable direction for pins 4, 5, 6, 7: 1111000
//    GPIO_PORTD_PUR_R |= 0x02;   // switch 1 PUR
//    GPIO_PORTD_PDR_R |= 0x04;   // switch 2 PDR

    GPIO_PORTC_DATA_R |= 0b1011000;

//    a. Turn off all LEDs (note some output pins will be high, and some pins will be low).
    GPIO_PORTC_DATA_R &= ~GPIO_PORTC_DATA_R;

//    b. Enable the red LED.
    GPIO_PORTC_DATA_R |= RED;

//    c. Wait for external SW2 to be pressed.
    while(){
        break;
    }

//    d. Disable the red LED and enable the green LED.
    GPIO_PORTC_DATA_R &= ~RED;
    GPIO_PORTC_DATA_R |= GREEN;

//    e. Wait for 1s (using the waitMicrosecond function from wait.c )
    waitMicrosecond(1000);

//    f. Enable the blue LED.
    GPIO_PORTC_DATA_R |= BLUE;

//    g. Wait for external SW1 to be pressed.
    while(){
        break;
    }

//    h. Wait for 500ms
    waitMicrosecond(500);

//    i. Toggle the yellow LED
    GPIO_PORTC_DATA_R |= YELLOW;

//    j. Go to step h (yellow LED will continuously flash



    while(1);

}
