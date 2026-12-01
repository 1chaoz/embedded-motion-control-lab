
#include <stdio.h>
#include "pi_controller.h"
#include "first_order_plant.h"

/**
 * @brief 闭环积分饱和实验
 *
 * 前5s设置不可达目标值2.0，使积分持续累积；
 * 后5s降低目标值至0.6，观察系统恢复过程。
 *
 * 控制器具备输出限幅和条件积分抗饱和功能。
 * 验证抗积分饱和算法对系统恢复性能的改善。
 */
int main(void)
{
    PI_Position pi;
    FirstOrderPlant plant;

    float target;
    float ts = 0.01f;

    for (int mode = 0; mode < 3; mode++)
    {
        // 每组实验重新初始化控制器和被控对象
        // Kp=2，Ki=4，输出范围0～1.2
        // tau=0.5，初始输出为0
        PI_Init(&pi, 2.0f, 4.0f, ts, 0.0f, 1.2f);
        FirstOrder_Init(&plant, 0.5f, ts, 0.0f);

        // 打印当前实验模式
        if (mode == 0)
        {
            printf("调用无限幅PI\n");
            printf("PI_Calculate_Unlimited\n");
        }
        else if (mode == 1)
        {
            printf("调用限幅PI，无抗积分饱和\n");
            printf("PI_Calculate\n");
        }
        else
        {
            printf("调用限幅PI，有抗积分饱和\n");
            printf("PI_Calculate_AntiWindup\n");
        }


        for (int i = 0; i < 1000; i++)
        {
            // 设置当前目标值
            if (i < 500)
            {
                target = 2.0f;
            }
            else
            {
                target = 0.6f;
            }

            // 读取当前反馈值
            float actual = plant.output;

            float control = 0.0f;

            // 根据实验模式选择控制算法
            if (mode == 0)
            {
                // 调用无限幅PI
                control = PI_Calculate_Unlimited(&pi, target, actual);
            }
            else if (mode == 1)
            {
                // 调用限幅PI，无抗积分饱和
                control = PI_Calculate(&pi, target, actual);
            }
            else
            {
                // 调用限幅PI，有抗积分饱和
                control = PI_Calculate_AntiWindup(&pi, target, actual);
            }

            // 更新被控对象
            float actual_new = FirstOrder_Update(&plant, control);

            // 每隔0.5s打印实验结果
            if ((i + 1) % 50 == 0)
            {
                // 打印时间、目标值、系统输出、
                // 控制输出和积分状态
                // 时间使用(i + 1) * ts
                printf("Time=%.2f, Target=%.2f, Actual=%.4f, "
                    "Control=%.4f, Integral=%.4f\n",
                    (i + 1) * ts, target, actual_new,
                    control, pi.integral);
            }

        }
    }


    return 0;
}
