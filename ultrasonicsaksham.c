#include "stm32f4xx.h"

int main(void)
{
    unsigned int echo_time;
    float distance;

    HAL_Init(); //This initializes the Hardware Abstraction Layer (HAL)


 
    //  SystemClock_Config();

    //  lcd_init();
    //  lcd_clear();

    /* Initialize all configured peripherals */
    // TRIG PB0
    // ECHO PC4
    // Initialize the clocks for the timer6 and ports pins PB1 and PC5

    //stm32 peripherals off initially
    /*
        RCC -> reset and clock control
        AHB1ENR -> AHB1 peripheral enable register
        bit1 = GPIOB clock

        similarly enable gpioc clock
        similarly enable timer 6 clock 

    */
    RCC->AHB1ENR |= (1 << 1); // GPIOB
    RCC->AHB1ENR |= (1 << 2); // GPIOC
    RCC->APB1ENR |= (1 << 4); // timer6
    //its APB and not AHB



    /*
        GPIO MODER register 
        MODER (Mode Register) determines if a pin is an input or an output.
        each stm32 pin has modes

        00 --> ip
        01 --> op
        10 --> alt func
        11 --> analog


     TRIG Pin : GPIOB->MODER |= (1 << 2); : 
        shd be op mode which is PB1
        PB1 uses bit2 and bit3 ,and we need op so 1<<2
        
    ECHO pin : GPIOC->MODER &= ~(3 << 10);
    its PC5, input, uses bits 10 and 11
    so shd be 00, so we clear it as posi 10 and 11

    BUZZER config : GPIOB->MODER |= (1 << 4);
    PB2 as op


    
    
    */

    // Initialize the TRIG and ECHO Pins
    GPIOB->MODER |= (1 << 2);   // PB1 TRIG pin as output
    GPIOC->MODER &= ~(3 << 10); // PC5 ECHO pin as input
    GPIOB->MODER |= (1 << 4);   // Buzzer as output

    /*
        timer configuration
        stm32 is 16Mhz clock, so 16mil cnts/sec


        TIM6->PSC = 16 --> prescaler divides clock (16Mhz/16 -> 1Mhz)

        CR1 -->control register
        bit0 : timer enable

    
    
    
    */

    TIM6->PSC = 16;      // 16MHz /16 1 us counting , PSC is the Prescaler
    TIM6->CR1 |= 1 << 0; // enable timer

    HAL_Delay(100);

    while (1)
    {

        /*
        
            IDR : ip data register
            ODR : op data register

            used to set op pin high or low

            PC5 -> ECHO pin
        
        */
        while (((GPIOC->IDR) & (1 << 5))); // wait till echo pin HIGH
          
        HAL_Delay(10);

        GPIOB->ODR |= (1 << 1); // TRIG PIN HIGH

        TIM6->CNT = 0; // start counting from 0
        while ((TIM6->CNT) < 12); // wait for delay of 12 s
            

        GPIOB->ODR &= ~(1 << 1); // TRIG PIN LOW

        while (!((GPIOC->IDR) & (1 << 5))); // wait for echo pin to go HIGH
           

        TIM6->CNT = 0; // start counting timer from 0
        while (((GPIOC->IDR) & (1 << 5))) // wait till ECHO pin goes LOW
                       
        echo_time = TIM6->CNT; // get the count in us

        distance = (float)(echo_time * 0.034) / 2;

        if (distance > 10)
        {
            HAL_GPIO_WritePin(GPIOB, GPIO_PIN_2, GPIO_PIN_RESET);
        }
        else
        {
            HAL_GPIO_WritePin(GPIOB, GPIO_PIN_2, GPIO_PIN_SET);
        }
    }
}
















#include "stm32f4xx.h"

int main(void)
{
    unsigned int echo_time;
    float distance;

    HAL_Init(); // Initializes the Hardware Abstraction Layer (background tasks & delays)

    /* =========================================================================
       STEP 1: WAKE UP THE HARDWARE (CLOCK ENABLE)
       Concept: To save battery, all STM32 parts are turned OFF by default.
       We use the RCC (Reset and Clock Control) register like a main breaker box 
       to route power/clocks to the specific ports we need.

       - AHB1 (Advanced High-performance Bus) handles fast things like GPIO pins.
       - APB1 (Advanced Peripheral Bus) handles slower things like Timers.
       ========================================================================= */
    RCC->AHB1ENR |= (1 << 1)| (1 << 2); // Turn ON power to Port B (for TRIG and Buzzer)
    // Turn ON power to Port C (for ECHO)
    RCC->APB1ENR |= (1 << 4); // Turn ON power to Timer 6 (our stopwatch)


    /* =========================================================================
       STEP 2: CONFIGURE THE PINS (MODER)
       Concept: The MODER (Mode Register) gives every single pin exactly 2 bits 
       to declare its job.
       00 = Input (Listening/Reading)
       01 = Output (Shouting/Writing)
       10 = Alternate Function (like UART/SPI)
       11 = Analog (like reading a potentiometer)
       ========================================================================= */
    
    // TRIG Pin (PB1): Needs to be an OUTPUT (01). Pin 1 uses bit 2 and bit 3.
    // By shifting a '1' to position 2, we set it to 01.
    GPIOB->MODER |= (1 << 2)|(1 << 4); 
    
    // ECHO Pin (PC5): Needs to be an INPUT (00). Pin 5 uses bit 10 and bit 11.
    // ~(3 << 10) is a mask that forces both bits 10 and 11 to become '0'.
    GPIOC->MODER &= ~(3 << 10); 
    
    // BUZZER Pin (PB2): Needs to be an OUTPUT (01). Pin 2 uses bit 4 and bit 5.



    /* =========================================================================
       STEP 3: CONFIGURE THE STOPWATCH (TIMER 6)
       Concept: The STM32's heart beats at 16 MHz (16 million times per second).
       That is too fast! We want to count in Microseconds (us).
       
       PSC (Prescaler) divides the clock. 16 MHz / 16 = 1 MHz.
       Now, the timer counts exactly 1 tick every 1 microsecond. Perfect!
       ========================================================================= */
    TIM6->PSC = 16;      // Slow the clock down to 1 tick per microsecond
    TIM6->CR1 |= 1 << 0; // CR1 (Control Register 1) Bit 0 is the timer's ON/OFF switch. Turn it ON.

    HAL_Delay(100);      // Give the hardware a fraction of a second to stabilize

    while (1)
    {
        /* =========================================================================
           IDR (Input Data Register): Used to READ what is happening outside.
           ODR (Output Data Register): Used to CONTROL the outside world.
           ========================================================================= */

        // 1. WAIT FOR QUIET
        // If the ECHO pin (PC5) is already HIGH (1), there is noise in the air.
        // Wait here doing nothing (;) until the pin drops to LOW (0).
        while (((GPIOC->IDR) & (1 << 5))) ; 
          
        HAL_Delay(10); // Wait 10ms to ensure any old sound waves have faded away.

        // 2. THE SHOUT (TRIGGER)
        // Put our "hand on the shoulder". Set TRIG (PB1) to HIGH.
        GPIOB->ODR |= (1 << 1); 

        TIM6->CNT = 0; // Reset our stopwatch to 0.

        // The sensor requires a minimum 10-microsecond trigger pulse to wake up.
        // We wait here until our stopwatch reaches 12 microseconds to be safe.
        while ((TIM6->CNT) < 12) ; 
            
        // Take our "hand off". Set TRIG (PB1) back to LOW. The sensor now fires the sound!
        GPIOB->ODR &= ~(1 << 1); 


        // 3. WAIT FOR THE ECHO TO START
        // The sound is traveling. The ECHO pin is currently LOW (0).
        // Wait right here until the sensor hears the bounce and pulls ECHO to HIGH (1).
        while (!((GPIOC->IDR) & (1 << 5))) ; 
           

        // 4. MEASURE THE ECHO TIME
        // The echo has returned! Start the stopwatch from 0.
        TIM6->CNT = 0; 

        // While the ECHO pin remains HIGH, wait here and let the stopwatch run.
        while (((GPIOC->IDR) & (1 << 5))) ; 
                       
        // The moment ECHO goes LOW, the loop breaks. Grab the final time!
        echo_time = TIM6->CNT; // Get the count in microseconds.

        // Calculate distance: (Time * Speed of Sound) / 2 (since it traveled there and back)
        distance = (float)(echo_time * 0.034) / 2;

        // 5. ALARM LOGIC
        if (distance > 10)
        {
            // Object is far. Turn buzzer OFF (RESET = LOW)
            HAL_GPIO_WritePin(GPIOB, GPIO_PIN_2, GPIO_PIN_RESET);
        }
        else
        {
            // Object is closer than 10cm! Turn buzzer ON (SET = HIGH)
            HAL_GPIO_WritePin(GPIOB, GPIO_PIN_2, GPIO_PIN_SET);
        }
    }
}