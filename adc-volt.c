// ADC  VOLTAGE CODE

//(note: rotate on board blue colour potentiometer , maX VALUE-3.3)







//ADOCR, ADOCGR






#include "lpc214x.h"
#include <stdio.h>

// LCD control pins
#define RS (1<<11)//0->command, 1->data
#define RW (1<<20)//0->write, 1->read
#define EN (1<<10)

// Delay
void delay(unsigned int time)
{
    unsigned int i, j;
    for (i = 0; i < time; i++)
        for (j = 0; j < 6000; j++)
}

// LCD Functions
void lcd_cmd(unsigned char cmd)
{
    IO1CLR = 0x00FF0000;
    IO1SET = (cmd << 16);

    IO0CLR = RS;


    IO0CLR = RW;
    IO0SET = EN;
    delay(2);
    IO0CLR = EN;
}

void lcd_data(unsigned char data)
{
    IO1CLR = 0x00FF0000;
    IO1SET = (data << 16);

    IO0SET = RS;

    IO0CLR = RW;
    IO0SET = EN;
    delay(2);
    IO0CLR = EN;
}

void lcd_string(char *str)
{
    while (*str)
        lcd_data(*str++);
}

void lcd_init()
{
    lcd_cmd(0x38);
    lcd_cmd(0x0C);
    lcd_cmd(0x06);
    lcd_cmd(0x01);
    delay(5);
}

// ADC Init (P0.28 ? AD1.1)
void adc_init()
{
    PINSEL1 |= (1 << 24); // P0.28 as AD1.1
    PINSEL1 &= ~(1 << 25);
    //P0.28 is connected as AD0.1, 
    //pinsel register uses 2 bits per pin
    //for P0.28 pinsel1 bits 24 and 25
    //01->ADC functions
    //therefore bit24=1, bit25=0


    AD0CR = (1 << 1) | // Select channel AD1.1
            (4 << 8) | // clock divider
            (1 << 21); // Enable ADC

    //AD0CR is ADC0 control register. controls which adc channel to use, adc on/off, clock speed, start conversion
}

// Read ADC
unsigned int adc_read()
{
    AD0CR |= (1 << 24); // Start conversion
    //

    while (!(AD0GDR & (1 << 31)));
         // Wait till done

    //ad0gdr is global data register, contains adc result and done flag

    return (AD0GDR >> 6) & 0x3FF; // 10-bit result

    //result stored in bit 15:6 so shift right(result in lower bits)

    //and 0x3ff is 10 bits(1023)

    //final adc val in 0->1023
}

int main()
{
    char buffer[16];
    float value;

    IO0DIR |= RS | RW | EN;
    IO1DIR |= 0x00FF0000;

    lcd_init();
    adc_init();

    while (1)
    {
        value = adc_read();

        lcd_cmd(0x01); // Clear display
        lcd_string("ADC Value:");
        value = (value * 3.3) / 1023.0; // Conversion of ADC to voltage max=3.3V

        //basically adc give digital number, we need actual voltage
        

        lcd_cmd(0xC0); // Second line
        sprintf(buffer, "%f", value);
        lcd_string(buffer);

        delay(50);
    }
}
