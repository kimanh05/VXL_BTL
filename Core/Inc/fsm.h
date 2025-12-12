//#ifndef INC_FSM_H_
//#define INC_FSM_H_
//
//#include <button.h>
//#include "main.h"
//
//#define INIT           0
//#define AUTO_R1_G2     1
//#define AUTO_R1_Y2     2
//#define AUTO_G1_R2     3
//#define AUTO_Y1_R2     4
//
//#define MODE_1         0
//#define MODE_2         1
//#define MODE_3         2
//#define MODE_4         3
//
//extern int status;
//extern int mode;
//
//void FSM_Init(void);
//void enterState(int new_state, int r1, int y1, int g1, int r2, int y2, int g2);
//void setTrafficLED(int r1, int y1, int g1, int r2, int y2, int g2);
//void check_button(void);
//void Task_FSM(void);
//void Task_BlinkLED(void);
//void Task_7Seg(void);
//
//void lcd_show_auto_mode(int t1, int t2);
//void lcd_show_config(int mode, int inc_value);
//
//#endif /* INC_FSM_H_ */


#ifndef INC_FSM_H_
#define INC_FSM_H_

#include "button.h"
#include "main.h"

/* ============================
   STATE DEFINITIONS
   ============================ */
#define INIT           0
#define AUTO_R1_G2     1
#define AUTO_R1_Y2     2
#define AUTO_G1_R2     3
#define AUTO_Y1_R2     4

/* ============================
   MODE DEFINITIONS
   ============================ */
#define MODE_1         0   // AUTO MODE
#define MODE_2         1   // CONFIG RED
#define MODE_3         2   // CONFIG YELLOW
#define MODE_4         3   // CONFIG GREEN

/* ============================
   GLOBAL VARIABLES
   ============================ */
extern int status;
extern int mode;

/* ============================
   FUNCTION PROTOTYPES
   ============================ */

// Change traffic light state
void enterState(int new_state,
                int r1, int y1, int g1,
                int r2, int y2, int g2);

// Set LEDs (2-bit LED module)
void setTrafficLED(int r1, int y1, int g1,
                   int r2, int y2, int g2);

// Handle all buttons
void check_button(void);

// FSM main task
void Task_FSM(void);

// Blink task (Mode 2–4)
void Task_BlinkLED(void);

// LCD display utilities
void lcd_show_auto_mode(int t1, int t2);
void lcd_show_config(int mode, int inc_value);

#endif /* INC_FSM_H_ */
