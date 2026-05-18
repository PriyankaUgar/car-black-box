/* 
 * File:   black_box.h
 * Author: Poomani Krishna
 *
 * Created on 28 April, 2026, 5:32 PM
 */

#ifndef BLACK_BOX_H
#define	BLACK_BOX_H

#include <xc.h>
#include "clcd.h"
#include "adc.h"
#include "i2c.h"
#include "ds1307.h"
#include "matrix_keypad.h" 
#include "external_eeprom.h"

unsigned char key;
/* Enum for maintaining the app state */
typedef enum {
    e_dashboard, e_main_menu, e_view_log, e_set_time, e_download_log, e_clear_log
} State_t;


extern State_t state; // App state

unsigned char speed[4];

unsigned char events[9][3] = {"ON", "GN", "GN1", "GN2", "GN3", "GN4", "GN5", "GR", "C" } ;
int pos;


//Function declarations

//Dashboard function declaration
void view_dashboard(void);

//Storing events function declaration
void event_store(void);


//main menu function declaration
void display_main_menu(void);


//View log function declaration
void view_log(void);

//Reading events function declaration
void event_reader(void);

//Set time function declaration
void set_time(void);

//Download log function _decleration
void download_log(void);

//Clear log function declaration
void clear_log(void);

// display speed
void display_speed(void);

// display gear shifting
void display_gear_shifting(void);

#endif	/* BLACK_BOX_H */

