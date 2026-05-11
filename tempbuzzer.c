#include <lpc214x.h>
#include <stdio.h>

// LCD control pins
#define RS (1 << 11)
#define RW (1 << 20)
#define EN (1 << 10)

// Buzzer pin
#define BUZZER (1 << 21)

// Delay
void delay(unsigned int time)
{
    unsigned int i, j;
    for(i = 0; i < time; i++)
        for(j = 0; j < 6000; j++);
}

// LCD Command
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

// LCD Data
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

// LCD String
void lcd_string(char *str)
{
    while(*str)
        lcd_data(*str++);
}

// LCD Init
void lcd_init()
{
    lcd_cmd(0x38);
    lcd_cmd(0x0C);
    lcd_cmd(0x06);
    lcd_cmd(0x01);
    delay(5);
}

// ADC Init (P0.28 = AD0.1)
void adc_init()
{
    PINSEL1 |= (1 << 24);
    PINSEL1 &= ~(1 << 25);

    AD0CR = (1 << 1) |   // Select AD0.1
            (4 << 8) |   // Clock divider
            (1 << 21);   // Enable ADC
}

// Read ADC
unsigned int adc_read()
{
    AD0CR |= (1 << 24);   // Start conversion

    while(!(AD0GDR & (1 << 31))); // Wait till done

    return (AD0GDR >> 6) & 0x3FF;
}

int main()
{
    char buffer[16];
    float voltage, temp;
    unsigned int adc_val;

    // LCD pins output
    IO0DIR |= RS | RW | EN;
    IO1DIR |= 0x00FF0000;

    // Buzzer output
    IO1DIR |= BUZZER;

    lcd_init();
    adc_init();

    while(1)
    {
        adc_val = adc_read();

        // Convert ADC value to voltage
        voltage = (adc_val * 3.3) / 1023.0;

        // LM35: 10mV = 1°C
        temp = voltage * 100;

        lcd_cmd(0x01);

        lcd_string("Temp: ");

        sprintf(buffer, "%.2f C", temp);

        lcd_cmd(0xC0);
        lcd_string(buffer);

        // Temperature check
        if(temp >= 35)
        {
            IO1SET = BUZZER;   // Buzzer ON
        }
        else
        {
            IO1CLR = BUZZER;   // Buzzer OFF
        }

        delay(50);
    }
}