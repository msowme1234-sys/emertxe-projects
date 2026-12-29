/*
DOCUMENTATION:

Name:Sowmeka
Reg.no: 26005_042
Start date: 10/12/2026
End date: 20/12/2026
Description : Developed a CAN-based automotive dashboard using Embedded C to 
receive and display vehicle parameters through CAN communication on an LCD.

*/



#include "adc.h"
#include "can.h"
#include "ecu1_sensor.h"
#include "msg_id.h"
#include "uart.h"
#include "matrix_keypad.h"
#include "clcd.h"



void init_config()
{
    init_adc();
    init_matrix_keypad();
//    init_clcd();
    init_can();
}

int main()
{
    init_config();
    while(1)
    {
        get_speed();
        get_gear_pos();
    }
}