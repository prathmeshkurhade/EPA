
#include <lpc214x.h>

// Control pins
#define RS (1<<11)//0->command, 1->data
#define RW (1<<20)//0->write, 1->read
#define EN (1<<10)


// Delay function
void delay(unsigned int time) {
    unsigned int i, j;
    for(i = 0; i < time; i++)
        for(j = 0; j < 6000; j++);
}

// LCD Command
void lcd_cmd(unsigned char cmd) {
    IO1CLR = 0x00FF0000;          // Clear data pins P1.16–P1.23
    IO1SET = (cmd << 16);       // Send command to data pins

    //data pins are 1.16 to 1.23 so use IO1, rest all are IO0

    IO0CLR = RS;                // RS = 0 (Command)
    IO0CLR = RW;                // RW = 0 (Write)

    IO0SET = EN;                // EN = 1
    delay(2);
    IO0CLR = EN;                // EN = 0
}

// LCD Data
void lcd_data(unsigned char data) {
    IO1CLR = 0x00FF0000;
    IO1SET = (data << 16);

    IO0SET = RS;                // RS = 1 (Data)
    IO0CLR = RW;                // RW = 0

    IO0SET = EN;
    delay(2);
    IO0CLR = EN;
}

// LCD Initialization
void lcd_init() {
    lcd_cmd(0x38);   // 8-bit mode, 2 lines
    lcd_cmd(0x0C);   // Display ON, cursor OFF
    lcd_cmd(0x06);   // Auto increment
    lcd_cmd(0x01);   // Clear display
    delay(5);
}

// LCD String
void lcd_string(char *str) {
    while(*str) {
        lcd_data(*str++);
    }
}

int main() {
    // Set directions
    IO0DIR |= RS | RW | EN;         // Control pins as output
    //lpc sends signals to lcd, so they are op
    IO1DIR |= 0x00FF0000;             // P1.16–P1.23 as output

    lcd_init();                     // Initialize LCD
    lcd_string("HELLO");            // Display message

    while(1);
}

