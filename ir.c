
#include <lpc214x.h>
#define IR_PIN (1 << 30)
#define BUZZER_PIN (1 << 20)

void delay_ms(unsigned int ms)
{
    unsigned int i, j;
    for (i = 0; i < ms; i++)
        for (j = 0; j < 300; j++)
            ;
}

int main(void)
{
    PINSEL0 = 0x00000000;
    PINSEL1 = 0x00000000;
    PINSEL2 = 0x00000000;

    // set all gpio

    IO0DIR &= ~(1 << 30);//ir pin ip
    IO1DIR |= (1 << 20);//buzzer op
    IO1DIR &= ~(1 << 30); //extra

    while (1)
    {
        if (!(IO0PIN & IR_PIN)) // Object detected (LOW)
            //IO0PIN 0 means object detected,so whole and 0 , therefore become 1 cuz !

        {
            IO1SET = BUZZER_PIN; // Buzzer ON
            delay_ms(200);

            IO1CLR = BUZZER_PIN; // Buzzer OFF
            delay_ms(200);
        }
        else
        {
            IO1CLR = BUZZER_PIN; // Keep buzzer OFF
        }
    }
}
