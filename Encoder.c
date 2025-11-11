#include "Encoder.h"
#include "stm32f1xx_hal.h"
#include "tim.h"

void Encoder_Init(void)
{
    // 启动定时器 3 和 5
    HAL_TIM_Encoder_Start(&htim3, TIM_CHANNEL_ALL);
    HAL_TIM_Encoder_Start(&htim5, TIM_CHANNEL_ALL);
}

// 获取左电机编码器速度（单位：脉冲）
uint32_t L_Encoder_Get_Speed(void)
{
    uint32_t encoder_count = __HAL_TIM_GET_COUNTER(&htim3);  // 读取 TIM3 编码器计数器
    __HAL_TIM_SET_COUNTER(&htim3, 0);  // 重置计数器
    return encoder_count;
}

// 获取右电机编码器速度（单位：脉冲）
uint32_t R_Encoder_Get_Speed(void)
{
    uint32_t encoder_count = __HAL_TIM_GET_COUNTER(&htim5);  // 读取 TIM5 编码器计数器
    __HAL_TIM_SET_COUNTER(&htim5, 0);  // 重置计数器
    return encoder_count;
}

// 将编码器脉冲数转换为线速度（单位：米/秒）
float EncoderSpeedToMS(uint32_t count)
{
    // 计算轮子每秒转速（rps），假设每圈的脉冲数为 ENCODER_PPR
    float rps = ((float)count / ENCODER_PPR) / SAMPLE_PERIOD / REDUCTION_RATIO;
    
    // 计算轮子的线速度（mm/s）
    float v_mm_s = rps * (RADIUS_OF_TYRE * 2.0f * 3.14f);  // 使用轮子的周长公式
    // 转换为 m/s
    return v_mm_s / 1000.0f;
}
