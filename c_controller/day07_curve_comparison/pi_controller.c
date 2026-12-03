#include "pi_controller.h"



// 初始化函数
void PI_Init(PI_Position *controller,
             float kp,
             float ki,
             float ts,
             float output_min,
             float output_max)
{
    controller->kp = kp;
    controller->ki = ki;
    controller->ts = ts;
    controller->integral = 0.0f;
    controller->output_min = output_min;
    controller->output_max = output_max;
}


// 复位函数
void PI_Reset(PI_Position *controller)
{
    controller->integral = 0.0f;
}



// 控制计算函数，有输出限幅，无积分抗饱和
float PI_Calculate(PI_Position *controller,
                   float target,
                   float actual)
{
    float error;
    float output;

    error = target - actual;

    controller->integral += error * controller->ts;

    output = controller->kp * error
           + controller->ki * controller->integral;
           
    if(output > controller->output_max)
    {
        output = controller->output_max;
    }
    else if(output < controller->output_min)
    {
        output = controller->output_min;
    }

    return output;
}


/**
 * 条件积分抗饱和算法
 * 通过试探积分判断本次积分更新是否会加剧饱和。
 */
float PI_Calculate_AntiWindup(PI_Position *controller,
                             float target,
                             float actual)
{
    float error;
    float integral_trial;
    float output_trial;
    float output;

    // 1. 计算当前误差
    error = target - actual;

    // 2. 计算试探积分，不直接修改原积分状态
    integral_trial = controller->integral
                   + error * controller->ts;

    // 3. 计算未限幅的试探控制输出
    output_trial = controller->kp * error
                 + controller->ki * integral_trial;

    // 4. 判断是否允许更新积分
    // 上限饱和且误差为正：冻结积分
    // 下限饱和且误差为负：冻结积分
    // 其他情况：接受试探积分
    if ((output_trial > controller->output_max && error > 0.0f) ||
        (output_trial < controller->output_min && error < 0.0f))
    {
        // 本次积分更新会加剧饱和，保留原积分状态
    }
    else
    {
        // 接受试探积分
        controller->integral = integral_trial;
    }

    // 5. 根据最终确定的积分状态重新计算控制输出
    output = controller->kp * error
           + controller->ki * controller->integral;

    // 6. 对实际控制输出进行上下限限制
    if(output > controller->output_max)
    {
        output = controller->output_max;
    }
    else if(output < controller->output_min)
    {
        output = controller->output_min;
    }

    // 7. 返回控制输出
    return output;

}

// 无限幅，无积分抗饱和
float PI_Calculate_Unlimited(PI_Position *controller,
                             float target,
                             float actual)
{
    float error;
    float output;

    error = target - actual;

    controller->integral += error * controller->ts;

    output = controller->kp * error
           + controller->ki * controller->integral;

    return output;
}