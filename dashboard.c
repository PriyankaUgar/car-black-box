/*
 * File:   dashboard.c
 * Author: Poomani Krishna
 *
 * Created on 28 April, 2026, 5:31 PM
 */


#include "black_box.h"

void view_dashboard(void)
{
    // Display the title on 1st line
    clcd_print("  TIME   EV  SP ",LINE1(0));
    
    // fetch data from RTC
    get_time();
    // Display time
    display_time();
    
    // fetch data from pot
    display_speed();
    
    // display gear shifting
    display_gear_shifting();
}

void display_speed(void)
{
    unsigned short adc_val = read_adc(CHANNEL4) / 1023; // Range from 0 to 100
    
    speed[0] = (adc_val / 100) + 48;
    speed[1] = ((adc_val / 10) % 10) + 48;
    speed[2] = (adc_val % 10) + 48;
    
    clcd_print(speed,LINE2(12));
}

void display_gear_shifting()
{
    if(key == MK_SW1)  // increment the gear
    {
        if(pos < 7)
            pos++;
    }
    else if(key == MK_SW2) // decrement the gear
    {
        if(pos > 1)
            pos--;
    }
    else if(key == MK_SW3)// collision
        pos = 8;
    
    clcd_print(events[pos], LINE2(9));
}

void event_store(void)
{
    static unsigned int addr = 0x00, log_count;
    int i;
    for( i = 0; i < 8; i++)
        write_external_eeprom(addr++, time[i]);

    write_external_eeprom(addr++, events[pos][0]);
    write_external_eeprom(addr++, events[pos][1]);

    for( i = 0; i < 3; i++)
        write_external_eeprom(addr++, speed[i]);

    if(log_count < 10)
    {
        ++log_count;
        write_external_eeprom(130, log_count);
    }

    if(addr == 129)
    {
        addr = 0x00;
    }
}