//adc

#include <lpc214x.h>

#define RS (1<<11)
#define RW (1<<20)
#define EN (1<<10)

void delay(){
    unsigned int i, j;
    for(i =0; i<1000; i++){
        for(j=0; j<1000; j++)
    }
}
//data/CMD in in 1, rs rw ew in 0
void lcd_cmd(unsigned int cmd){
    IO1CLR = 0x00ff0000;

    IO1SET = (cmd<<16)

    IO0CLR = RS;
    IO0SET = RW;

    IO0SET = EN;
    delay();
    IO0CLR = EN;
}
void lcd_data(unsigned char data){
    IO1CLR = 0x00ff0000;

    IO1SET = (cmd<<16)

    IO0SET = RS;
    IO0SET = RW;

    IO0SET = EN;
    delay();
    IO0CLR = EN;


}

void print(char *str){
    while(*str){
        lcd_data(*str++);
    }
}

void lcd_init(){
    lcd_cmd(0x38);
    lcd_cmd(0x0C);
    lcd_cmd(0x01);
    lcd_cmd(0x06);
}

void adc_init(){
    PINSEL1 |= (1<<24);
    PINSEL1 &= ~(1<<25);

    ADOCR = (1<<1)|
            (4<<8)|
            (1<<21);
}

unsigned int adc_reac(){
    ADOCR |= (1<<24);

    while(!(AD0GDR & (1<<31)));

    return (AD0GDR >> 6) & (0X3FF);
}

int main(){
    char buffer[16];
    float value;

    IO0DIR |= RS | RW |EW;
    IO1DIR |= 0x00ff0000;


    lcd_init();
    lcd_data();

    while(1){

        value =adc_read();
        lcd_cmd(0X01);
        lcd_string("ADC value:");
        value =(value*3.3)/1023.0;


        lcd_cmd(0x0c);
        sprintf(buffer, "%f" ,value);
        lcd_string(buffer);
        delay();
    }
}





//