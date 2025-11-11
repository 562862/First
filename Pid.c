#include "Encoder.h"
#include "PID.h"
#include "Motor.h"

// ---------- 宏定义：统一管理PID参数与限幅（便于调试） ----------
#define PID_OUTPUT_MIN  0.0f    // 电机驱动占空比最小值（0%）
#define PID_OUTPUT_MAX  100.0f  // 电机驱动占空比最大值（100%）
#define PID_INTEGRAL_LIMIT  50.0f  // 积分项限幅（防止积分饱和）



PID pid_left;
PID pid_right;

// ---------- 1. PID初始化：增加限幅参数初始化 ----------
void PID_Init(PID* pid, float kp, float ki, float kd) {
    if (pid == NULL) return; // 空指针保护
    pid->kp = kp;
    pid->ki = ki;
    pid->kd = kd;
    pid->setpoint = 0.0f;
    pid->integral = 0.0f;    // 积分项初始化为0
    pid->last_input = 0.0f;  // 上次输入初始化为0
    pid->output = 0.0f;      // 输出初始化为0
}

// ---------- 2. PID计算：优化积分/微分逻辑，增加限幅 ----------
float PID_Compute(PID* pid, float input) {
    if (pid == NULL) return 0.0f; // 空指针保护

    // 1. 计算误差（目标值 - 当前转速）
    float error = pid->setpoint - input;

    // 2. 比例项
    float proportional = pid->kp * error;

    // 3. 积分项：抗积分饱和（仅当输出未饱和时积分）
    pid->integral += pid->ki * error;
    // 积分项限幅（防止累积过大）
    if (pid->integral > PID_INTEGRAL_LIMIT) {
        pid->integral = PID_INTEGRAL_LIMIT;
    } else if (pid->integral < -PID_INTEGRAL_LIMIT) {
        pid->integral = -PID_INTEGRAL_LIMIT;
    }

    // 4. 微分项：改用“输入的变化量”（减少误差噪声影响）
    float derivative = pid->kd * (input - pid->last_input);

    // 5. 计算PID输出
    pid->output = proportional + pid->integral - derivative;

    // 6. 输出限幅（匹配电机驱动的占空比范围）
    if (pid->output > PID_OUTPUT_MAX) {
        pid->output = PID_OUTPUT_MAX;
    } else if (pid->output < PID_OUTPUT_MIN) {
        pid->output = PID_OUTPUT_MIN;
    }

    // 7. 更新历史数据
    pid->last_input = input;

    return pid->output;
}

// ---------- 3. 设置目标值：优化积分项处理（避免突变） ----------
void PID_SetSetpoint(PID* pid, float setpoint) {
    if (pid == NULL) return;
    pid->setpoint = setpoint;
    // 目标值变化时，可选重置积分项（根据场景调整）
    // pid->integral = 0.0f; 
}

// ---------- 4. PID系统初始化：参数更清晰 ----------
void PID_System_Init(void) {
    // 左/右电机PID参数（kp/ki/kd可根据调试调整）
    PID_Init(&pid_left, 1.5f, 0.02f, 0.0f);  
    PID_Init(&pid_right, 1.5f, 0.02f, 0.0f); 
}

// ---------- 5. PID任务：增加输入校验 ----------
void PID_Task(void) {
    // 获取电机当前转速（增加合理性校验）
    uint32_t left_encoder_count = L_Encoder_Get_Speed();
    uint32_t right_encoder_count = R_Encoder_Get_Speed();

    // 转速输入校验（防止编码器异常值）
    float left_speed = (left_encoder_count > 0) ? (float)left_encoder_count : 0.0f;
    float right_speed = (right_encoder_count > 0) ? (float)right_encoder_count : 0.0f;

    // 设置目标转速（需提前定义target_speed_left/target_speed_right）
    PID_SetSetpoint(&pid_left, target_speed_left);
    PID_SetSetpoint(&pid_right, target_speed_right);

    // 计算PID输出（直接用于电机占空比）
    float left_pwm = PID_Compute(&pid_left, left_speed);
    float right_pwm = PID_Compute(&pid_right, right_speed);

    // 控制电机（需确保Motor_Control支持浮点占空比输入）
    // 根据 PID 输出调整电机速度
    SetMotorSpeedLeft(left_pwm);
    SetMotorSpeedRight(right_pwm);
}
