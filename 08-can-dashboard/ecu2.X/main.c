#include "ecu2_sensor.h"
#include "adc.h"
#include "can.h"
#include "msg_id.h"
#include "uart.h"
#include "ssd_display.h"
#include <xc.h>

void init_config(void)
{
   init_adc();
   init_digital_keypad();
   init_ssd_control();
   TRISB0 = 0;
   TRISB1 = 0;
   TRISB6 = 0;
   TRISB7 = 0;
   init_can();
}
int main()
{
        init_config();
    //call the functions
    while(1)
    {
    
        get_rpm();
        process_indicator();
    }
}
