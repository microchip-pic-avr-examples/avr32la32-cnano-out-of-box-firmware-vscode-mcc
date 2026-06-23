/*
© [2026] Microchip Technology Inc. and its subsidiaries.

    Subject to your compliance with these terms, you may use Microchip 
    software and any derivatives exclusively with Microchip products. 
    You are responsible for complying with 3rd party license terms  
    applicable to your use of 3rd party software (including open source  
    software) that may accompany Microchip software. SOFTWARE IS ?AS IS.? 
    NO WARRANTIES, WHETHER EXPRESS, IMPLIED OR STATUTORY, APPLY TO THIS 
    SOFTWARE, INCLUDING ANY IMPLIED WARRANTIES OF NON-INFRINGEMENT,  
    MERCHANTABILITY, OR FITNESS FOR A PARTICULAR PURPOSE. IN NO EVENT 
    WILL MICROCHIP BE LIABLE FOR ANY INDIRECT, SPECIAL, PUNITIVE, 
    INCIDENTAL OR CONSEQUENTIAL LOSS, DAMAGE, COST OR EXPENSE OF ANY 
    KIND WHATSOEVER RELATED TO THE SOFTWARE, HOWEVER CAUSED, EVEN IF 
    MICROCHIP HAS BEEN ADVISED OF THE POSSIBILITY OR THE DAMAGES ARE 
    FORESEEABLE. TO THE FULLEST EXTENT ALLOWED BY LAW, MICROCHIP?S 
    TOTAL LIABILITY ON ALL CLAIMS RELATED TO THE SOFTWARE WILL NOT 
    EXCEED AMOUNT OF FEES, IF ANY, YOU PAID DIRECTLY TO MICROCHIP FOR 
    THIS SOFTWARE.
*/



#include "mcc_generated_files/system/system.h"
#include "mcc_generated_files/touch/include/touch_api_ptc.h"
#include "application.h"


// Definitions
// Delay between transmission of ramUpValue data to Data Visualizer 
#define RAMP_DELAY_MS    (30U) 
// Value to load into TCB0 CCMP register for 1 second timer interrupt; CCMP = (F_CPU / Prescaler) * Desired_Time
#define LED_DELAY_1S     (19530U) 
// Value to load into TCB0 CCMP register for 200 millisecond timer interrupt; CCMP = (F_CPU / Prescaler) * Desired_Time
#define LED_DELAY_200MS  (3906U)  
// UART command '1' to switch to program 1
#define CMD_BLINK_LED     '1' 
// UART command '2' to switch to program 2 
#define CMD_RAMPUP_GRAPH  '2'      
#define START_OF_FRAME   0x03
#define END_OF_FRAME     0xFC

// Global variables 
static bool isTouchPressed = false; 
// Toggles between two LED blink interval
static bool blinkIntervalState = false; 
static volatile bool isSwitchPressed = false; 
static programs_t currentProgram = BLINK_LED; 
extern volatile uint8_t measurement_done_touch;
static uint8_t ramUpValue = 0;

// Function declaration
static void CLI_Command_Execute(uint8_t command);
static uint8_t CLI_Read(void);
static void ChangeLEDBlinkSpeedOnEvent(void);
static void DetectTouchPress(void);
static void VaryLEDBlinkTime(void);
static void TCB0_Reset(void);
static void PlotRampOnTouchPress(void);
static void PlotRampInDataVisualizer(void);

void PrintMenu(void)
{
    printf("\r\n");
    printf("*********************************************************************************************************\r\n");
    printf("*                       Out of the box application for AVR32LA32 Curiosity Nano                         *\r\n");
    printf("*********************************************************************************************************\r\n");
    printf("*        MMMMMMMMMNddhysyyyysyyhdmMMNNNMMMMM                                                            *\r\n");
    printf("*        MMMMMMmhssssssssssssssssshMNmmMMMMM                                                            *\r\n");
    printf("*        MMMMdyssssssssssssssssssssyNMMMMMMM                                                            *\r\n");
    printf("*        MMmyssssso-`.ossssssso-.-osymMMMMMM                                                            *\r\n");
    printf("*        Mdssssss/`   `/sssss:    `+ssdMMMMM       __  __ _                     _     _                 *\r\n");
    printf("*        mssssss/       -sss-       /ssyNMMM      |  \\/  (_)                   | |   (_)                *\r\n");
    printf("*        yssssoso-       .oso.       -ssymMM      | \\  / |_  ___ _ __ ___   ___| |__  _ _ __            *\r\n");
    printf("*        ysso- -ss/`      `/ss-       .ossdM      | |\\/| | |/ __| '__/ _ \\ / __| '_ \\| | '_ \\           *\r\n");
    printf("*        ys+`   .os+`       :ss/`      `/ssh      | |  | | | (__| | | (_) | (__| | | | | |_) |          *\r\n");
    printf("*        y:      `+so-       .os+`       :sh      |_|  |_|_|\\___|_|  \\___/ \\___|_| |_|_| .__/           *\r\n");
    printf("*        m`      -osss/       -sso-       /M                                           | |              *\r\n");
    printf("*        Mh`   `/ssssss+`    :sssss/     -NM                                           |_|              *\r\n");
    printf("*        MMm: -osssssssso-`.+sssssss+`  +NMM                                                            *\r\n");
    printf("*        MMMMhysssssssssssssssssssssso+mMMMM                                                            *\r\n");
    printf("*        MMMMMMNdysssssssssssssssssydNMMMMMM                                                            *\r\n");
    printf("*        MMMMMMMMMNmdhyyysssyyhhdmMMMMMMMMMM                                                            *\r\n");
    printf("*********************************************************************************************************\r\n");
    printf("*                                                                                                       *\r\n");
    printf("* -Press a key corresponding to a program:                                                              *\r\n");
    printf("* '1' - Default program; LED blinking - Press switch or touch button to vary the LED blinking frequency *\r\n");
    printf("* '2' - Ramp graph displayed on data streamer for the duration of touch on the touch button            *\r\n");
    printf("*                                                                                                       *\r\n");
    printf("*                                                                                                       *\r\n");
    printf("* -Press any key to view the menu again                                                                 *\r\n");
    printf("*********************************************************************************************************\r\n");
}

void CLI_Run(void)
{
    uint8_t ch = 0;
    
    ch = CLI_Read();    
    if((ch != (uint8_t)'\n') && (ch != (uint8_t)'\r') && (ch !=(uint8_t)'\0'))
    {
        CLI_Command_Execute(ch);
    }
}

static void CLI_Command_Execute(uint8_t command)
{
    switch(command)
    {
        case CMD_BLINK_LED:
            if(currentProgram != BLINK_LED)
            {
                currentProgram = BLINK_LED;
                // Default LED blink speed
                TCB0.CCMP = LED_DELAY_1S; 
                // Enabling TCB0 interrupts to toggle LED
                TCB0.INTCTRL = 0x1;
                blinkIntervalState = false;
                printf("Program changed: LED blinking \r\n");
                printf("Press the switch or touch the button to change the LED's blinking interval\r\n");
            }
            else
            {
                printf("Program 1 is active currently\r\n");
            }
            break;
            
        case CMD_RAMPUP_GRAPH:
            if(currentProgram != RAMPUP_GRAPH)
            {
                TCB0_Reset();
                currentProgram = RAMPUP_GRAPH;           
                printf("Program changed: plotting ramp up graph\r\n");
                printf("Continuously press the touch button to display a ramp-up graph\r\n");
            }
            else
            {
                printf("Program 2 is active currently\r\n");
            }
            break;
            
        default:
            // Print the menu for the user to choose the option
            PrintMenu();
            break;
    }
}

static uint8_t CLI_Read(void)
{
    uint8_t result = (uint8_t)'\0'; 

    if (USART0_IsRxReady() != 0)
    {
        result = USART0_Read();
    }

    return result; 
}

void DEMO_Run(void)
{
    if(currentProgram == BLINK_LED)
    {
        // Change the LED blinking interval upon detection of switch press or touch press
        ChangeLEDBlinkSpeedOnEvent();
    }
    else if(currentProgram == RAMPUP_GRAPH)
    {
        // Plot a ramp Up graph for the duration of touch, when touch press is detected
        PlotRampOnTouchPress();
    }
    else
    {
        // Existing program will be running if no command is received
    }
}

static void ChangeLEDBlinkSpeedOnEvent(void)
{  
    // Switch press is detected by Interrupt-On-Change on SW0 pin
    
    DetectTouchPress();
    if (isSwitchPressed || isTouchPressed)
    {
        VaryLEDBlinkTime();
        isSwitchPressed = false;
        isTouchPressed = false;
    }
}

static void PlotRampOnTouchPress(void)
{
    LED0_SetHigh();
    touch_process();
    if(measurement_done_touch ==1U)
    {
        measurement_done_touch = 0;
        if((((uint8_t)get_sensor_state(0)) & (uint8_t)0x80) != 0U)
        {
            LED0_SetLow();
            if (ramUpValue < 255U)
            {
                ramUpValue++;
            }
        }
        else
        {
            LED0_SetHigh();
            ramUpValue = 0;                
        }
        PlotRampInDataVisualizer();
    }
}    

static void DetectTouchPress(void)
{
    // Prevents multiple triggers for a single touch 
    static bool touchInProgress = false; 

    touch_process();
     if(measurement_done_touch ==1U)
    {
        measurement_done_touch = 0U;
        if((((uint8_t)get_sensor_state(0)) & (uint8_t)0x80) != 0U)
        { 
            if (!touchInProgress)
            {
                isTouchPressed = true;
                touchInProgress = true;
            }
        }
        else
        {
            touchInProgress = false;
        } 
   }
}

void DetectSwitchPress(void)
{
    // Debounce delay
    _delay_ms(20);
    if (!(PORTC.IN & PIN0_bm))
    {   
        isSwitchPressed = true;
    }

}

static void VaryLEDBlinkTime(void)
{    
    LED0_SetLow();
    // Toggles the state of LED blinking speed
    blinkIntervalState = !blinkIntervalState; 
    // Disable TCB0 interrupt to prevent ISR execution during CCMP update and reset timer counter
    TCB0_Reset(); 
    // Update timer compare value based on current blink interval state
    TCB0.CCMP = (blinkIntervalState == false) ? LED_DELAY_1S : LED_DELAY_200MS; 
    TCB0.INTCTRL = 0x1;
}

static void TCB0_Reset(void)
{
    TCB0.INTFLAGS = TCB_CAPT_bm;
    TCB0.INTCTRL = 0x00;
    TCB0.CNT = 0x00;
}

void LEDToggle(void)
{
    LED0_Toggle(); 
}

static void PlotRampInDataVisualizer(void)
{
    while(!(UART0.IsTxReady()))
    {
            
    }
    USART0_Write(START_OF_FRAME);
    while(!(UART0.IsTxReady()))
    {
            
    }
    USART0_Write(ramUpValue);
    while(!(UART0.IsTxReady()))
    {
            
    }
    USART0_Write(END_OF_FRAME);
    _delay_ms(RAMP_DELAY_MS);
}
