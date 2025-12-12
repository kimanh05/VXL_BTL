#include "button.h"
#include "fsm.h"

int isButtonPressed()
{
    static int prev_mode = GPIO_PIN_SET;
    static int prev_inc  = GPIO_PIN_SET;
    static int prev_set  = GPIO_PIN_SET;

    int mode_now = HAL_GPIO_ReadPin(MODE_GPIO_Port, MODE_Pin);
    int inc_now  = HAL_GPIO_ReadPin(INCREASE_GPIO_Port, INCREASE_Pin);
    int set_now  = HAL_GPIO_ReadPin(SET_GPIO_Port, SET_Pin);

    // MODE
    if (mode_now == GPIO_PIN_RESET && prev_mode == GPIO_PIN_SET) {
        prev_mode = GPIO_PIN_RESET;
        return 1;
    }
    if (mode_now == GPIO_PIN_SET) prev_mode = GPIO_PIN_SET;

    // INCREASE
    if (inc_now == GPIO_PIN_RESET && prev_inc == GPIO_PIN_SET) {
        prev_inc = GPIO_PIN_RESET;
        return 2;
    }
    if (inc_now == GPIO_PIN_SET) prev_inc = GPIO_PIN_SET;

    // SET
    if (set_now == GPIO_PIN_RESET && prev_set == GPIO_PIN_SET) {
        prev_set = GPIO_PIN_RESET;
        return 3;
    }
    if (set_now == GPIO_PIN_SET) prev_set = GPIO_PIN_SET;

    return 0;
}

void Task_Button_Read(void)
{
    check_button();
}
