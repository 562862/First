#ifndef __PID_H
#define __PID_H



typedef struct {
    float kp;          // 比例系数
    float ki;          // 积分系数
    float kd;          // 微分系数
    float setpoint;    // 目标值
    float input;       // 当前输入值
    float output;      // 输出值
    float integral;    // 积分项
    float last_error;  // 上次误差
    float last_input;  // 上次输入值
}PID;
// 目标速度（单位：米每秒）
extern float target_speed_left ;  // 目标速度 m/s
extern float target_speed_right ; // 目标速度 m/s


void PID_Init(PID* pid, float kp, float ki, float kd);
float PID_Compute(PID* pid, float input);
void PID_SetSetpoint(PID* pid, float setpoint);
extern void PID_System_Init(void);
void PID_Task(void);

#endif

