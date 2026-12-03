#ifndef PI_CONTROLLER_H
#define PI_CONTROLLER_H

/**
 * @brief 位置式PI控制器结构体
 */
typedef struct
{
    float kp;          // 比例系数
    float ki;          // 积分系数
    float ts;          // 采样周期，单位：s
    float integral;    // 当前累计积分状态
    float output_min;  // 控制输出下限
    float output_max;  // 控制输出上限
} PI_Position;

// 初始化函数
void PI_Init(PI_Position *controller,
             float kp,
             float ki,
             float ts,
             float output_min,
             float output_max);



/**
 * @brief 执行一次带输出限幅的位置式PI控制计算
 *
 * @param[in,out] controller PI控制器结构体指针
 * @param[in] target float类型，系统目标值
 * @param[in] actual float类型，系统当前反馈值
 *
 * @return float类型，限幅后的实际控制输出
 *
 * @pre 控制器已完成初始化
 *
 * @note target与actual必须使用相同单位
 * @note 每个采样周期应调用一次
 * @note 返回值位于output_min和output_max之间
 * @note 当前版本不具备抗积分饱和功能
 * @warning 即使输出达到上下限，积分状态仍然会更新
 * @warning 返回值为控制输入u[k]，而非系统反馈值y[k]
 */
float PI_Calculate(PI_Position *controller,
                   float target,
                   float actual);



/**
 * @brief 执行一次带条件积分抗饱和的位置式PI控制计算
 *
 * @param[in,out] controller PI_Position类型控制器结构体指针
 * @param[in] target float类型，系统目标值
 * @param[in] actual float类型，系统当前反馈值
 *
 * @return float类型，限幅后的控制输出u[k]
 *
 * @pre 控制器已完成初始化
 * @pre ki和ts必须大于0
 * @pre output_min必须小于output_max
 *
 * @note 使用条件积分法实现抗积分饱和
 * @note 当积分更新会加剧输出饱和时，冻结积分状态
 * @note 当积分更新有助于退出饱和时，允许积分更新
 * @note target与actual必须使用相同单位
 * @note 每个采样周期调用一次
 * @warning 返回值为控制输入，而不是被控对象的输出
 */
float PI_Calculate_AntiWindup(PI_Position *controller,
                             float target,
                             float actual);



/**
 * @brief 执行一次无限幅的位置式PI控制计算
 *
 * @param[in,out] controller PI_Position类型控制器结构体指针
 * @param[in] target float类型，系统目标值
 * @param[in] actual float类型，系统当前反馈值
 *
 * @return float类型，未经限幅的理论控制输出u[k]
 *
 * @pre 控制器已完成初始化
 * @pre ts必须大于0
 *
 * @note 每次调用都会更新积分状态
 * @note 不使用output_min和output_max参数
 * @note target与actual必须使用相同单位
 * @note 每个采样周期调用一次
 * @warning 仅用于理想系统仿真及对照实验
 * @warning 返回值可能超出实际执行器允许范围
 */
float PI_Calculate_Unlimited(PI_Position *controller,
                             float target,
                             float actual);


                             
/**
 * @brief 复位PI控制器的历史状态
 *
 * @param[in,out] controller PI控制器结构体指针
 *
 * @return 无返回值
 *
 * @note 仅清零积分状态
 * @note 保留kp、ki、ts、output_min和output_max
 * @pre 控制器已完成初始化
 */
void PI_Reset(PI_Position *controller);

#endif