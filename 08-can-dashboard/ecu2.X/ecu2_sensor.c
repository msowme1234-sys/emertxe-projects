#include "ecu2_sensor.h"
#include "adc.h"
#include "can.h"
#include "msg_id.h"
#include "uart.h"
#include "ssd_display.h"
#include "digital_keypad.h"
#include <xc.h>

#define _XTAL_FREQ 20000000
unsigned int rpm;
unsigned char rpm_str[5];
unsigned char ssd[4];
static unsigned char digit[] = {ZERO, ONE,TWO, THREE, FOUR, FIVE, SIX, SEVEN, EIGHT, NINE};


uint16_t msg_id;
uint8_t data[8];
uint8_t len;
uint16_t get_rpm()
{

    //Implement the rpm function
    rpm = ((read_adc(CHANNEL4)) / 10.23)*60;
    
    rpm_str[0] = (rpm / 1000) + 48;
    rpm_str[1] = ((rpm / 100) % 10) + 48;
    rpm_str[2] = ((rpm / 10)% 10) + 48;
    rpm_str[3] = (rpm % 10) + 48;
    rpm_str[4] = '\0';
    
   // ssd[0] = rpm / 1000+48;
//    ssd[1] = (rpm / 100) % 10+48;
//    ssd[2] = (rpm / 10) % 10+48;
//    ssd[3] = rpm % 10+48;
//    
//    display(ssd);
    
    can_transmit(RPM_MSG_ID,rpm_str,4);
    __delay_ms(80);
//    can_receive(&msg_id, data, &len);
//    data[len] = '\0';
//    display(data);
}
unsigned char key;
unsigned char ch;
//unsigned int flag;
unsigned int delay = 0;

IndicatorStatus process_indicator()
{
    //Implement the indicator function
    key = read_digital_keypad(STATE_CHANGE);
    
    if(key == SWITCH1)
    {
//        flag = 1;
        ch='L';
    }
    else if(key == SWITCH2)
    {
        ch='R';
//        flag = 2;
    }
    else if(key == SWITCH3)
    {
        ch='O';
//        flag = 3;
    }
    
    can_transmit(INDICATOR_MSG_ID,&ch,1);
    __delay_ms(80);
//    can_receive(&msg_id, data, &len);
    
    if(data[0] == 'L' && delay++ == 50)
    {
        delay = 0;
        RB6 = 0;
        RB7 = 0;
        RB0 = !RB0;
        RB1 = !RB1;
        
//        for(int i = 50000;i--;);
    }
    else if(data[0] == 'R' && delay++ == 50)
    {
        delay = 0;
         RB0 = 0;
        RB1 = 0;
        RB6 = !RB6;
        RB7 = !RB7;
//        for(int i = 50000;i--;);
    }
    else if(data[0] == 'O' && delay++ == 50)
    {
        delay = 0;
        RB0 = 0;
        RB1 = 0;
        RB6 = 0;
        RB7 = 0;
    }
    
//    data[len] = '\0';
}