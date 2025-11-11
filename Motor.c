#include "Motor.h"
// 引用CubeMX生成的TIM2句柄
extern TIM_HandleTypeDef htim2;  


void MotorA_Control(Motor_State state)
{
    switch(state){

         case MOTOR_FORWARD:
         HAL_GPIO_WritePin(GPIOB,GPIO_PIN_15,GPIO_PIN_SET);
         HAL_GPIO_WritePin(GPIOB,GPIO_PIN_14,GPIO_PIN_RESET);
        break;

         case MOTOR_BACKWARD:
         HAL_GPIO_WritePin(GPIOB,GPIO_PIN_15,GPIO_PIN_RESET);
         HAL_GPIO_WritePin(GPIOB,GPIO_PIN_14,GPIO_PIN_SET);
         break;

         case MOTOR_STOP:
         default:
        HAL_GPIO_WritePin(GPIOB,GPIO_PIN_15,GPIO_PIN_RESET);
        HAL_GPIO_WritePin(GPIOB,GPIO_PIN_14,GPIO_PIN_RESET);
            break;
    }
}


void MotorB_Control(Motor_State state)
{
    switch(state){

         case MOTOR_FORWARD:
         HAL_GPIO_WritePin(GPIOB,GPIO_PIN_13,GPIO_PIN_SET);
         HAL_GPIO_WritePin(GPIOB,GPIO_PIN_12,GPIO_PIN_RESET);
         break;


         case MOTOR_BACKWARD:
         HAL_GPIO_WritePin(GPIOB,GPIO_PIN_13,GPIO_PIN_RESET);
         HAL_GPIO_WritePin(GPIOB,GPIO_PIN_12,GPIO_PIN_SET);
        break;

         case MOTOR_STOP:
         default:
            HAL_GPIO_WritePin(GPIOB,GPIO_PIN_13,GPIO_PIN_RESET);
             HAL_GPIO_WritePin(GPIOB,GPIO_PIN_12,GPIO_PIN_RESET);
                break;
    }
}


/**
  * @brief  左电机（TIM2_CH3）速度控制
  */
void SetMotorSpeedLeft(float speed)
{
    // 限制速度范围0~100
    speed = (speed < 0) ? 0 : (speed > 100) ? 100 : speed;

    // 计算PWM比较值（匹配TIM2的ARR自动重装值）
    uint32_t arr_val = __HAL_TIM_GET_AUTORELOAD(&htim2);
    uint32_t compare_val = (uint32_t)(speed / 100.0f * arr_val);

    // 设置TIM2_CH3的占空比
    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_3, compare_val);
}

/**
  * @brief  右电机（TIM2_CH4）速度控制
  */
void SetMotorSpeedRight(float speed)
{
    speed = (speed < 0) ? 0 : (speed > 100) ? 100 : speed;

    uint32_t arr_val = __HAL_TIM_GET_AUTORELOAD(&htim2);
    uint32_t compare_val = (uint32_t)(speed / 100.0f * arr_val);

    // 设置TIM2_CH4的占空比
    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_4, compare_val);
}