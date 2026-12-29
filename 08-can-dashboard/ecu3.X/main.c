#include <xc.h>
#include <stdint.h>
#include "can.h"
#include "clcd.h"
#include "msg_id.h"
#include "message_handler.h"
//#include "isr.h"
#include "timer0.h"
//
//static init_leds() {
//    TRISB = 0x08; // Set RB2 as output, RB3 as input, remaining as output
//    PORTB = 0x00;
//}

static void init_config(void) {
    // Initialize CLCD and CANBUS
    init_clcd();
    
    
     TRISB0 = 0;
     TRISB1 = 0;
     TRISB6 = 0;
     TRISB7 = 0;
    // Enable Interrupts
//    PEIE = 1;
//    GIE = 1;
//    init_timer0();
     init_can();
}
uint16_t msg_id;
uint8_t data[8];
uint8_t len;
unsigned int delay = 0;
void main(void) {
    // Initialize peripherals
    init_config();

    clcd_print("SP GR RPM  IND",LINE1(0));
    /* ECU1 main loop */
    while (1) {
        // Read CAN Bus data and handle it
        can_receive(&msg_id, data, &len);
        
        data[len] = '\0';
        
        if(msg_id == SPEED_MSG_ID)
        {
            clcd_print(data, LINE2(0));
        }
        else if(msg_id == GEAR_MSG_ID)
        {
            clcd_print(data, LINE2(3));
        }
        else if(msg_id == RPM_MSG_ID)
        {
            clcd_print(data, LINE2(6));
        }
        else if(msg_id == INDICATOR_MSG_ID)
        {
            if(data[0] == 'L')
            {
                if(delay++ == 50)
                {
                    delay = 0;
                    RB0 = !RB0;
                    RB1 = !RB1;
                }
                clcd_print("<--", LINE2(11));
            }
            else if(data[0] == 'O')
            {
                PORTB = 0;
                clcd_print("OFF", LINE2(11));
            }
            else if(data[0] == 'R')
            {
                if(delay++ == 50)
                {
                    RB6 = !RB6;
                    RB7 = !RB7;
                }
                clcd_print("-->", LINE2(11));
            }
        }
        //process_canbus_data();
        
    }

    return;
}
