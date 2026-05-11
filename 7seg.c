
#include <lpc214x.h>

// Segment codes (Common Anode)
unsigned char seg_code[10] = {
    0xC0, 0xF9, 0xA4, 0xB0, 0x99,
    0x92, 0x82, 0xF8, 0x80, 0x90};

// Delay
void delay(unsigned int t)
{
    unsigned int i, j;
    for (i = 0; i < t; i++)
        for (j = 0; j < 6000; j++)
            ;
}

int main()
{

    IO1DIR |= 0x00FF0000; // P1.16–P1.23 segments

    IO0DIR |= (1 << 10) | (1 << 11) | (1 << 12); // digit control pins

    while (1)
    {

        unsigned int i;
        for (i = 0; i < 10; i++)
        {

            IO0SET = (1 << 10) | (1 << 11) | (1 << 12);
            IO0CLR = (1 << 10);

            // Send segment data
            IO1CLR = 0x00FF0000;
            IO1SET = (seg_code[i] << 16);

            delay(500);
        }
    }
}
