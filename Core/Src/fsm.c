#include "fsm.h"
#include "i2c-lcd.h"
#include "main.h"
#include <stdio.h>
#include <string.h>

int status = AUTO_R1_G2;
int mode   = MODE_1;

static int led1_time = 5;
static int led2_time = 3;

static int red_time    = 5;
static int yellow_time = 2;
static int green_time  = 3;

static int blink_state = 0;

static int cnt  = 0;
static int next = 0;
static int flag = 0;

/* Lưu nội dung LCD để tránh ghi lại -> không nháy */
static char lcd_line0[17] = "";
static char lcd_line1[17] = "";

// row = 0 -> dòng 1, row = 1 -> dòng 2
static void lcd_update_line(int row, const char* text) {
    char* buf = (row == 0) ? lcd_line0 : lcd_line1;

    if (strcmp(buf, text) == 0) return;   // Không đổi -> khỏi ghi

    strcpy(buf, text);
    lcd_goto_XY(row + 1, 0);             // I2C: row = 1 hoặc 2
    lcd_send_string((char*)text);
}

// AUTO MODE DISPLAY
void lcd_show_auto_mode(int t1, int t2) {

    char line0[17];
    char line1[17];

    sprintf(line0, " AUTO MODE     ");
    sprintf(line1, "L1:%02d  L2:%02d ", t1, t2);

    lcd_update_line(0, line0);
    lcd_update_line(1, line1);
}

// CONFIG MODE DISPLAY
void lcd_show_config(int mode, int inc_value) {

    char line0[17];
    char line1[17];

    int set_value =
        (mode == MODE_2) ? red_time :
        (mode == MODE_3) ? yellow_time :
                           green_time;

    if (mode == MODE_2)       sprintf(line0, "CONFIG: RED    ");
    else if (mode == MODE_3)  sprintf(line0, "CONFIG:YELLOW  ");
    else if (mode == MODE_4)  sprintf(line0, "CONFIG: GREEN  ");
    else                      sprintf(line0, "CONFIG:        ");

    sprintf(line1, "INC:%02d SET:%02d ", inc_value, set_value);

    lcd_update_line(0, line0);
    lcd_update_line(1, line1);
}

// LED MODULE 2-BIT (L1A/L1B, L2A/L2B)

static void setModuleLED(int color,
                         GPIO_TypeDef* PA, uint16_t A,
                         GPIO_TypeDef* PB, uint16_t B)
{
    switch (color)
    {
        case 0: // OFF (00)
            HAL_GPIO_WritePin(PA, A, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(PB, B, GPIO_PIN_RESET);
            break;

        case 1: // YELLOW (01)
            HAL_GPIO_WritePin(PA, A, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(PB, B, GPIO_PIN_SET);
            break;

        case 2: // GREEN (10)
            HAL_GPIO_WritePin(PA, A, GPIO_PIN_SET);
            HAL_GPIO_WritePin(PB, B, GPIO_PIN_RESET);
            break;

        case 3: // RED (11)
            HAL_GPIO_WritePin(PA, A, GPIO_PIN_SET);
            HAL_GPIO_WritePin(PB, B, GPIO_PIN_SET);
            break;
    }
}

// TRAFFIC LED CONTROL (map R/Y/G → 2 bit)

void setTrafficLED(int r1, int y1, int g1,
                   int r2, int y2, int g2)
{
    uint8_t code1 =
        r1 ? 3 :
        y1 ? 1 :
        g1 ? 2 : 0;

    uint8_t code2 =
        r2 ? 3 :
        y2 ? 1 :
        g2 ? 2 : 0;

    // LED 1: L1A, L1B
    setModuleLED(code1, L1A_GPIO_Port, L1A_Pin,
                        L1B_GPIO_Port, L1B_Pin);

    // LED 2: L2A, L2B
    setModuleLED(code2, L2A_GPIO_Port, L2A_Pin,
                        L2B_GPIO_Port, L2B_Pin);
}

void enterState(int new_state,
                int r1, int y1, int g1,
                int r2, int y2, int g2)
{
    status = new_state;
    setTrafficLED(r1, y1, g1, r2, y2, g2);
}

// BUTTON HANDLER
void check_button(void)
{
    int button_event = isButtonPressed();
    if (button_event == 0) return;

    switch (button_event)
    {
        case 1:  // MODE
            next = (next + 1) % 4;
            mode = MODE_1 + next;
            cnt  = 0;
            flag = (mode != MODE_1);

            lcd_clear_display();  // chỉ clear khi đổi mode
            lcd_line0[0] = 0;     // reset cache để vẽ lại
            lcd_line1[0] = 0;

            if (mode != MODE_1) {
                // tắt đèn khi vào mode config
                setTrafficLED(0,0,0, 0,0,0);
                lcd_show_config(mode, cnt);
            } else {
                // khi quay lại MODE_1, giữ thời gian hiện tại
                lcd_show_auto_mode(led1_time, led2_time);
            }
            break;

        case 2:  // INCREASE
            if (flag) cnt++;
            if (cnt > 99) cnt = 0;

            if (mode != MODE_1)
                lcd_show_config(mode, cnt);

            break;

        case 3:  // SET
            switch (mode)
            {
                case MODE_2:
                    red_time = cnt;
                    break;

                case MODE_3:
                    yellow_time = cnt;
                    break;

                case MODE_4:
                    // chỉ set nếu hợp lệ: red = yellow + green
                    if (red_time == yellow_time + cnt)
                        green_time = cnt;
                    if (red_time != yellow_time + cnt) {
                    	red_time = 5;
                    	yellow_time = 2;
                    	green_time = 3;
                    }
                    break;

                default:
                    break;
            }

            cnt = 0;
            if (mode != MODE_1)
                lcd_show_config(mode, cnt);
            break;
    }
}

// AUTO MODE FSM
static void mode_normal(void)
{
    lcd_show_auto_mode(led1_time, led2_time);

    if (led1_time > 0) led1_time--;
    if (led2_time > 0) led2_time--;

    switch (status)
    {
        case AUTO_R1_G2:
            enterState(AUTO_R1_G2, 1,0,0, 0,0,1);

            if (led2_time <= 0) {
                // sang R1-Y2: dùng yellow_time hiện tại
                led2_time = yellow_time;
                status = AUTO_R1_Y2;
            }
            break;

        case AUTO_R1_Y2:
            enterState(AUTO_R1_Y2, 1,0,0, 0,1,0);

            if (led2_time <= 0) {
                // sang G1-R2: dùng green/red time hiện tại
                led1_time = green_time;
                led2_time = red_time;
                status = AUTO_G1_R2;
            }
            break;

        case AUTO_G1_R2:
            enterState(AUTO_G1_R2, 0,0,1, 1,0,0);

            if (led1_time <= 0) {
                // sang Y1-R2
                led1_time = yellow_time;
                status = AUTO_Y1_R2;
            }
            break;

        case AUTO_Y1_R2:
            enterState(AUTO_Y1_R2, 0,1,0, 1,0,0);

            if (led1_time <= 0) {
                // sang R1-G2: bắt đầu chu kỳ mới
                led1_time = red_time;
                led2_time = green_time;
                status = AUTO_R1_G2;
            }
            break;
    }
}

// BLINK MODES (MODE 2–3–4)
static void blinkLED(int red, int yellow, int green)
{
    blink_state = !blink_state;

    int color =
        red    ? 3 :
        yellow ? 1 :
        green  ? 2 : 0;

    // blink cả 2 hướng
    setModuleLED(blink_state ? color : 0,
                 L1A_GPIO_Port, L1A_Pin,
                 L1B_GPIO_Port, L1B_Pin);

    setModuleLED(blink_state ? color : 0,
                 L2A_GPIO_Port, L2A_Pin,
                 L2B_GPIO_Port, L2B_Pin);

    // LCD vẫn dùng config view
    lcd_show_config(mode, cnt);
}

// TASKS
void Task_FSM(void)
{
    check_button();

    if (mode == MODE_1)
        mode_normal();
}

void Task_BlinkLED(void)
{
    switch (mode)
    {
        case MODE_2: blinkLED(1,0,0); break;
        case MODE_3: blinkLED(0,1,0); break;
        case MODE_4: blinkLED(0,0,1); break;
        default: break;
    }
}
