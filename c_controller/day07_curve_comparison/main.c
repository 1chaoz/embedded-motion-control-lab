
#include <stdio.h>
#include "pi_controller.h"
#include "first_order_plant.h"

/**
 * @brief 三种PI控制策略闭环对比实验
 *
 * 三组控制系统拥有独立的控制器和被控对象，
 * 在相同的采样周期下进行闭环仿真。
 */
int main(void)
{
    float ts = 0.01f;
    float target;

    // 1. 定义三组控制器
    PI_Position pi_free;
    PI_Position pi_limited;
    PI_Position pi_anti;

    // 2. 定义三组被控对象
    FirstOrderPlant plant_free;
    FirstOrderPlant plant_limited;
    FirstOrderPlant plant_anti;

    // 3. 初始化第一组
    PI_Init(&pi_free, 2.0f, 4.0f,
            ts, 0.0f, 1.2f);
    FirstOrder_Init(&plant_free, 0.5f,
                    ts, 0.0f);

    // 初始化第二组
    PI_Init(&pi_limited, 2.0f, 4.0f,
            ts, 0.0f, 1.2f);
    FirstOrder_Init(&plant_limited, 0.5f,
                    ts, 0.0f);        

    // 初始化第三组
    PI_Init(&pi_anti, 2.0f, 4.0f,
            ts, 0.0f, 1.2f);
    FirstOrder_Init(&plant_anti, 0.5f,
                    ts, 0.0f);

    // 打开文件
    FILE *fp = fopen("day07_comparison.csv", "w");
    if (fp == NULL)
    {
        printf("Failed to open file.\n");
        return 1;
    }

    // 写入表头
    fprintf(fp,
        "time,target,"
        "y_free,u_free,"
        "y_limited,u_limited,"
        "y_anti,u_anti,"
        "I_free,I_limited,I_anti\n");

    // 4. 闭环仿真
    for (int i = 0; i < 1000; i++)
    {
        // 设置目标值
        // 前5s为2.0，后5s为0.6
        if (i < 500)
        {
            target = 2.0f;
        }
        else
        {
            target = 0.6f;
        }

        // 第一组：无限幅PI
        float actual_free = plant_free.output;

        float control_free =
            PI_Calculate_Unlimited(
                &pi_free, target, actual_free);
        // 更新第一组被制对象状态
        float y_free = FirstOrder_Update(
            &plant_free, control_free);

        // 第二组，仅限幅PI
        float actual_limited = plant_limited.output;

        float control_limited = PI_Calculate(
            &pi_limited,target,actual_limited);
        // 更新第二组被制对象状态
        float y_limited = FirstOrder_Update(
            &plant_limited, control_limited);


        // 第三组，抗积分饱和PI
        float actual_anti = plant_anti.output;

        float control_anti = PI_Calculate_AntiWindup(&pi_anti,target,actual_anti);

        // 更新第三组被制对象状态
        float y_anti = FirstOrder_Update(
            &plant_anti, control_anti);


        // 每隔0.5s打印三组系统输出
        if ((i + 1) % 50 == 0)
        {
            // 打印时间、目标值、y_free、y_limited、y_anti
            printf("%.1f, %.1f, %.4f, %.4f, %.4f\n",(i + 1) * ts, target,y_free,y_limited,y_anti);
        }

        // 数据写入
        fprintf(fp,"%.2f, %.2f, %.6f, %.6f, %.6f, %.6f, %.6f, %.6f, %.6f, %.6f, %.6f\n",
            (i + 1) * ts, target, 
            y_free, control_free, y_limited, control_limited, y_anti, control_anti, 
            pi_free.integral, pi_limited.integral, pi_anti.integral);
    }

    // 关闭文件
    if (fclose(fp) != 0)
    {
        printf("Failed to close file.\n");
        return 1;
    }

    return 0;
}