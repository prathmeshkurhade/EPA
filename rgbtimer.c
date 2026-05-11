// RGB Using Timer Block

#include <lpc214x.h>

// RGB Pins
#define RED (1 << 21)
#define GREEN (1 << 22)
#define BLUE (1 << 23)

// Timer delay
void delay_sec(float sec)
{
    T0TCR = 0x02;       // timer control register, 0x02  is reset
    T0PR = 15000 - 1;   // prescale register ,sslows down extremely fast mainclock(0 -> 14999)
    T0MR0 = sec * 1000; // match register
    T0MCR = 0x04;       // match control register, it tells what to do when it reachers target , here 0x04 means Bit is highh, ie stop on match(written in datasheet)

    T0TCR = 0x01; // turned on enable button, timet starts
    while (T0TC != T0MR0)
        ;         // totc is timer counter
    T0TCR = 0x00; // dibsable timer
}

int main()
{

    PINSEL2 = 0x00000000;         // Imp
    IO1DIR |= RED | GREEN | BLUE; // Set as output

    while (1)
    {

        // ?? RED ON (10 sec)
        IO1SET = GREEN | BLUE; // OFF others
        IO1CLR = RED;          // ON red
        delay_sec(0.4);

        // ?? GREEN ON (5 sec)
        IO1SET = RED | BLUE;
        IO1CLR = GREEN;
        delay_sec(0.4);

        // ?? BLUE ON (1 sec)
        IO1SET = RED | GREEN;
        IO1CLR = BLUE;
        delay_sec(0.4);
    }
}
