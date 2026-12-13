#include "main.h"
#include "tim.h"
#include "gpio.h"

#define SERVO_CH1 htim2, TIM_CHANNEL_1
#define SERVO_CH2 htim2, TIM_CHANNEL_2
#define SERVO_CH3 htim2, TIM_CHANNEL_3
#define SERVO_CH4 htim2, TIM_CHANNEL_4
#define SERVO_CH5 htim2, TIM_CHANNEL_5
#define SERVO_CH6 htim2, TIM_CHANNEL_6

#define TRIG_PIN  GPIO_PIN_0
#define ECHO_PIN  GPIO_PIN_1
#define IR_PIN    GPIO_PIN_2
#define BEEP_PIN  GPIO_PIN_3

uint16_t servo_angle_to_pulse(uint8_t angle)
{
    if (angle > 180)
        angle = 180;
    return 500 + angle * 11;
}

void servo_set_angle(TIM_HandleTypeDef *htim, uint32_t ch, uint8_t angle)
{
    __HAL_TIM_SET_COMPARE(htim, ch, servo_angle_to_pulse(angle));
}

void beep_on(void)
{
    HAL_GPIO_WritePin(GPIOA, BEEP_PIN, GPIO_PIN_SET);
}

void beep_off(void)
{
    HAL_GPIO_WritePin(GPIOA, BEEP_PIN, GPIO_PIN_RESET);
}

float get_ultrasonic_distance(void)
{
    uint32_t time = 0;
    uint32_t timeout = 100000;

    HAL_GPIO_WritePin(GPIOA, TRIG_PIN, GPIO_PIN_RESET);
    HAL_Delay(1);
    HAL_GPIO_WritePin(GPIOA, TRIG_PIN, GPIO_PIN_SET);
    HAL_Delay(10);
    HAL_GPIO_WritePin(GPIOA, TRIG_PIN, GPIO_PIN_RESET);

    while (HAL_GPIO_ReadPin(GPIOA, ECHO_PIN) == GPIO_PIN_RESET && timeout--)
    {
        if (timeout == 0)
            return 999.0;
    }
    __HAL_TIM_SET_COUNTER(&htim1, 0);
    timeout = 100000;
    while (HAL_GPIO_ReadPin(GPIOA, ECHO_PIN) == GPIO_PIN_SET && timeout--)
    {
        time = __HAL_TIM_GET_COUNTER(&htim1);
        if (timeout == 0)
            return 999.0;
    }
    return time * 0.017;
}

uint8_t ir_detect(void)
{
    return HAL_GPIO_ReadPin(GPIOA, IR_PIN);
}

void arm_home(void)
{
    servo_set_angle(&htim2, TIM_CHANNEL_1, 90);
    servo_set_angle(&htim2, TIM_CHANNEL_2, 90);
    servo_set_angle(&htim2, TIM_CHANNEL_3, 90);
    servo_set_angle(&htim2, TIM_CHANNEL_4, 90);
    servo_set_angle(&htim2, TIM_CHANNEL_5, 90);
    servo_set_angle(&htim2, TIM_CHANNEL_6, 90);
    HAL_Delay(300);
}

void arm_grab(void)
{
    servo_set_angle(&htim2, TIM_CHANNEL_6, 30);
    HAL_Delay(300);
}

void arm_release(void)
{
    servo_set_angle(&htim2, TIM_CHANNEL_6, 120);
    HAL_Delay(300);
}

void arm_dance(void)
{
    for (int i = 0; i < 3; i++)
    {
        servo_set_angle(&htim2, TIM_CHANNEL_1, 60);
        servo_set_angle(&htim2, TIM_CHANNEL_2, 120);
        HAL_Delay(200);
        servo_set_angle(&htim2, TIM_CHANNEL_1, 120);
        servo_set_angle(&htim2, TIM_CHANNEL_2, 60);
        HAL_Delay(200);
    }
    arm_home();
}

int main(void)
{
    float dist;
    uint8_t ir_flag;

    HAL_Init();
    SystemClock_Config();
    MX_GPIO_Init();
    MX_TIM2_Init();
    MX_TIM1_Init();

    HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_1);
    HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_2);
    HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_3);
    HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_4);
    HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_5);
    HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_6);

    arm_home();

    while (1)
    {
        dist = get_ultrasonic_distance();
        ir_flag = ir_detect();

        if (dist < 15.0)
        {
            beep_on();
            arm_grab();
            HAL_Delay(500);
            arm_release();
            beep_off();
        }

        if (ir_flag == 0)
        {
            arm_dance();
        }

        HAL_Delay(100);
    }
}
