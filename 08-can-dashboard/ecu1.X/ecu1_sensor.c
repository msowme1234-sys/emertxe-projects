#include "ecu1_sensor.h"
#include "adc.h"
#include "can.h"
#include "msg_id.h"
#include "uart.h"
#include "clcd.h"
#include "matrix_keypad.h"

unsigned int sp;
unsigned char speed[3];
uint16_t msg_id;
uint8_t data[8];
uint8_t len;

uint16_t get_speed(void)
{
    sp = read_adc(CHANNEL4)/10.33;
    speed[0] = sp/10 + 48;
    speed[1] = sp%10 + 48;
    speed[2] = '\0';
    
//    clcd_print(speed, LINE1(0));     
    
    can_transmit(SPEED_MSG_ID,speed,2);
    __delay_ms(80);
//    can_receive(&msg_id, data, &len);
//    data[len] = '\0';
//    clcd_print(data, LINE1(0));
//    
}

unsigned char gear[9][3] = {"ON","G1","G2","G3","G4","G5","R","C "};
unsigned char key;
unsigned char index = 0;

unsigned char get_gear_pos(void)
{
    key = read_switches(STATE_CHANGE);
    
    if(key == MK_SW1)
    {
        if(index < 7)
        index++;
    }
    
    else if(key == MK_SW2)
    {
        if(index > 0)
        index--;
    }
    
    else if(key == MK_SW3)
    {
        index = 8;
    }
    
//    clcd_print(gear[index], LINE2(0));
    can_transmit(GEAR_MSG_ID,gear[index],2);
    __delay_ms(80);
//    can_receive(&msg_id, data, &len);
//    data[len] ='\0';
//    clcd_print(data, LINE2(0));
//    
}
