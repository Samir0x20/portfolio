/* ========================================
 *
 * Copyright YOUR COMPANY, THE YEAR
 * All Rights Reserved
 * UNPUBLISHED, LICENSED SOFTWARE.
 *
 * CONFIDENTIAL AND PROPRIETARY INFORMATION
 * WHICH IS THE PROPERTY OF your company.
 *
 * ========================================
*/
#include "project.h"
#include "keypad.h"
#include "stdbool.h"
#include "math.h"

float sine_wave_1[100];
int buffer = 0;
uint8 rxData;

CY_ISR(isr_uart_Handler){
    uint8 status = 0;
    do{
        // Checks if no UART Rx errors
        status = UART_ReadRxStatus();
        if ((status & UART_RX_STS_PAR_ERROR) || (status & UART_RX_STS_STOP_ERROR) || (status & UART_RX_STS_BREAK) || (status & UART_RX_STS_OVERRUN) ) {
            // Parity, framing, break or overrun error
            // ... process error
            LCD_Position(1,0);
            LCD_PrintString("UART err");
        }
        // Check that rx buffer is not empty and get rx data
        if ( (status & UART_RX_STS_FIFO_NOTEMPTY) != 0){
            rxData = UART_ReadRxData();
            UART_PutChar(rxData);
            LCD_Position(0,0);
            LCD_PrintString("     ");
            LCD_Position(0,0);
            LCD_PutChar(rxData);
            
        }
    }while ((status & UART_RX_STS_FIFO_NOTEMPTY) != 0);
}


void moveServo(uint8 motor, uint32 power){
    // Fonction qui bouge le server moteur
    if (motor == 1) PWM1_WriteCompare(power);
    else if (motor == 2) PWM2_WriteCompare(power);
}

bool timerInterrupt(uint16* timer_status){
    if (0x80 & Timer1_ReadStatusRegister()){
        if (*timer_status < 100) (*timer_status)++;
       
        else {
            *timer_status = 0;
            return true;
        }
    }
    return false;
}

void playSound(double mul){
    //Fonction qui active le son
    if (0x80 & Timer2_ReadStatusRegister()){  
        DAC_SetValue(sine_wave_1[buffer]*mul);
        buffer++;   
    } 
    if (buffer==100){buffer=0;} 
}



void initFunctions(){
    //Fonction qui initialise les composentes
    CyGlobalIntEnable; /* Enable global interrupts. */
    LCD_Start();
    keypadInit();
    PWM1_Start();
    PWM2_Start();
    DAC_Start();
    DAC_SetValue(0);
    Timer1_Start();
    Timer2_Start();
    ADC_Start();
    MUX_Start();
    UART_Start();
    ISR_UART_StartEx(isr_uart_Handler);
}


void writeLeds(int led_12, int led_34){
    LED1_Write(led_12);
    LED2_Write(led_12);
    LED3_Write(led_34);
    LED4_Write(led_34);
}

int main(void)
{
    CyGlobalIntEnable; /* Enable global interrupts. */
    initFunctions();
    for (int i=0; i<100; i++)sine_wave_1[i] = sin(2*M_PI*(i+1)/100);
    uint16 score = 0;
    int reset_flag = 1;
    uint16 timer_status = 0;
    uint16* timer_ptr = &timer_status;
    char name[5];
    uint32 photo_jump = 0;
    uint32 photo_duck = 0;
    char key = 'z';
    _Bool tmp = false;;
    
    for(;;)
    {
        MUX_Select(0);
        ADC_StartConvert();
        if(ADC_IsEndConversion(ADC_WAIT_FOR_RESULT)){
        photo_jump = ADC_GetResult32();
        ADC_StopConvert();}
        MUX_Select(1);
        ADC_StartConvert();
        if(ADC_IsEndConversion(ADC_WAIT_FOR_RESULT)){
        photo_duck = ADC_GetResult32();
        ADC_StopConvert();}

        // partie du code qui performe le duck
        if (Duck_Read() || (photo_duck > 47000 && photo_jump < 47000) || key =='2'){
            moveServo(2, 3000);
            strcpy(name, "Duck");
            if (tmp) {
                UART_PutString("Duck");
                tmp = false;
            }
            playSound(1.1);
            writeLeds(0, 1);
        }
        // partie du code qui performe le jump
        if (Jump_Read() || photo_jump > 47000 || key =='8'){
            moveServo(1, 3000);
            playSound(1);
            reset_flag = 1;
            strcpy(name, "Jump");
            if (tmp) {
                UART_PutString("jump");
                tmp = false;
            }
            writeLeds(1, 0);
        }

        if(timerInterrupt(timer_ptr)){
            //reset la position des moteurs et reset les leds
            if (!((Jump_Read() || photo_jump > 47000 || key =='8') || (Duck_Read() || (photo_duck > 47000 && photo_jump < 47000) || key =='2'))){
                moveServo(1, 2000);
                moveServo(2, 2000);
                writeLeds(0, 0);
                strcpy(name, "");
                tmp = true;
            }

            if (reset_flag) score++;// Augmente le score toutes les interruptions
            key = keypadScan();
            //Affiche dans le LCD
            LCD_ClearDisplay();
            LCD_Position(1,0);
            LCD_PrintNumber(score);
            LCD_Position(0,0);
            LCD_PrintString(name);
        }
        // reset le score
        if (Reset_Score_Read()){
            score = 0;
            reset_flag = 0;
        }
    }
}

/* [] END OF FILE */
	