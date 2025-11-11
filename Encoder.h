#ifndef __ENCODER_H
#define __ENCODER_H

#include <stdint.h>

#define PI 3.1415926f   // 定义圆周率常量
#define ENCODER_PPR 52   // 每圈脉冲数
#define SAMPLE_PERIOD 0.01f  // 采样周期：10ms
#define REDUCTION_RATIO 20  // 减速比
#define RADIUS_OF_TYRE 0.05f  // 轮子半径（单位：米）

float EncoderSpeedToMS(uint32_t count);
uint32_t R_Encoder_Get_Speed(void);
uint32_t L_Encoder_Get_Speed(void);
void Encoder_Init(void);

#endif
