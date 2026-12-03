
%% Day 7：三种PI控制策略对比实验
% 读取C语言生成的CSV实验数据

clc;
clear;
close all;

%% 1. 读取CSV文件
data = readtable('day07_comparison.csv');

%% 2. 检查数据行数与列数
disp(size(data));


%% 3. 提取时间与目标值
time = data.time;
target = data.target;

%% 4. 提取三组系统输出
y_free = data.y_free;
y_limited = data.y_limited;
y_anti = data.y_anti;

%% 5. 提取三组控制量
u_free = data.u_free;
u_limited = data.u_limited;
u_anti = data.u_anti;

%% 6. 提取三组积分状态
I_free = data.I_free;
I_limited = data.I_limited;
I_anti = data.I_anti;

%% 7. 显示前几行与最后几行数据
disp(head(data));
disp(tail(data));

%% 8. 系统输出对比

% 创建图形窗口
figure;

% 绘制目标值
% CSV记录的是更新后的时刻，因此将目标值时间前移一个采样周期
stairs(time - 0.01, target, 'k--', 'LineWidth', 1.5);

hold on;

% 绘制三组系统输出
plot(time, y_free, 'b-', 'LineWidth', 1.5);
plot(time, y_limited, 'r-', 'LineWidth', 1.5);
plot(time, y_anti, 'g-', 'LineWidth', 1.5);

% 设置坐标轴名称
xlabel('Time (s)');
ylabel('System Output');

% 设置标题与图例
title('System Response Comparison');

legend('Target', 'Unlimited PI', ...
       'Limited PI', 'Anti-windup PI');

% 显示目标值切换时刻
xline(5, 'k:');

grid on;
xlim([0, 10]);

hold off;



%% 9. 控制量对比

% 创建图形窗口
figure;

% 绘制三组控制量
h1 = plot(time, u_free, 'b-', 'LineWidth', 1.5);

hold on;

h2 = plot(time, u_limited, 'r-', 'LineWidth', 1.5);
h3 = plot(time, u_anti, 'g-', 'LineWidth', 1.5);

% 绘制控制量上下限
h4 = yline(1.2, 'k--', '上限');
h5 = yline(0, 'k--', '下限');

% 标记目标值切换时刻
xline(5, 'k:');

% 设置坐标轴
xlabel('Time (s)');
ylabel('Control Output (u)');

% 设置标题
title('Control Output Comparison');

% 设置图例
legend([h1,h2,h3,h4,h5], ...
    {'无限幅PI','仅限幅PI','抗积分饱和PI','上限','下限'}, ...
    'Location','best');

% 设置网格和坐标轴范围
grid on;
xlim([0, 10]);
ylim([0, 4.5]);

hold off;



%% 10. 积分状态对比

% 创建图形窗口
figure;

% 绘制三组积分状态
h1 = plot(time, I_free, 'b-', 'LineWidth', 1.5);

hold on;

h2 = plot(time, I_limited, 'r-', 'LineWidth', 1.5);
h3 = plot(time, I_anti, 'g-', 'LineWidth', 1.5);

% 标记目标值切换时刻
xline(5, 'k:');

% 设置坐标轴
xlabel('Time (s)');
ylabel('Integral State (I)');

% 设置标题
title('Integral State Comparison');

% 设置图例
legend([h1,h2,h3], ...
    {'无限幅PI','仅限幅PI','抗积分饱和PI'}, ...
    'Location','best');

% 设置网格和坐标轴范围
grid on;
xlim([0, 10]);
ylim([0, 5]);

hold off;


%% 11. 定量分析控制性能

% 1. 计算最终稳态误差
% 分别计算三组控制器的稳态误差
ess_free = abs(y_free(end) - target(end));
ess_limited = abs(y_limited(end) - target(end));
ess_anti = abs(y_anti(end) - target(end));

% 2. 计算最大积分状态
% 分别计算三组控制器的最大积分状态
max_integral_free = max(I_free);
max_integral_limited = max(I_limited);
max_integral_anti = max(I_anti);

% 打印结果
fprintf('\n===== Control Performance =====\n');

fprintf('Steady-state error:\n');
fprintf('Unlimited PI: %.6f\n', ess_free);
fprintf('Limited PI: %.6f\n', ess_limited);
fprintf('Anti-windup PI: %.6f\n', ess_anti);

fprintf('\nMaximum integral state:\n');
fprintf('Unlimited PI: %.6f\n', max_integral_free);
fprintf('Limited PI: %.6f\n', max_integral_limited);
fprintf('Anti-windup PI: %.6f\n', max_integral_anti);



%% 12. 计算三种PI控制器的调节时间

% 1. 设置误差带
lower_bound = 0.588;
upper_bound = 0.612;

% 2. 设置目标值变化时刻
step_time = 5.0;

% 3. 提取目标值变化之后的数据
% 由于5.00s时仍使用旧目标值，所以从5.01s开始
idx_after = find(time > step_time);

time_after = time(idx_after);

y_free_after = y_free(idx_after);
y_limited_after = y_limited(idx_after);
y_anti_after = y_anti(idx_after);


%% 4. 计算无限幅PI的调节时间

% 判断每个采样点是否在误差带内
within_free = (y_free_after >= lower_bound) ...
            & (y_free_after <= upper_bound);

% 找到最后一个超出误差带的位置
last_out_free = find(~within_free, 1, 'last');

% 判断是否达到调节要求
if isempty(last_out_free)

    settling_time_free = time_after(1) - step_time;

elseif last_out_free == length(y_free_after)

    settling_time_free = NaN;

else

    settling_index_free = idx_after(last_out_free + 1);

    settling_time_free = time(settling_index_free) ...
                       - step_time;

end


%% 5. 计算仅限幅PI的调节时间

within_limited = (y_limited_after >= lower_bound) ...
               & (y_limited_after <= upper_bound);

last_out_limited = find(~within_limited, 1, 'last');

if isempty(last_out_limited)

    settling_time_limited = time_after(1) - step_time;

elseif last_out_limited == length(y_limited_after)

    settling_time_limited = NaN;

else

    settling_index_limited = idx_after(last_out_limited + 1);

    settling_time_limited = time(settling_index_limited) ...
                          - step_time;

end


%% 6. 计算抗积分饱和PI的调节时间

within_anti = (y_anti_after >= lower_bound) ...
            & (y_anti_after <= upper_bound);

last_out_anti = find(~within_anti, 1, 'last');

if isempty(last_out_anti)

    settling_time_anti = time_after(1) - step_time;

elseif last_out_anti == length(y_anti_after)

    settling_time_anti = NaN;

else

    settling_index_anti = idx_after(last_out_anti + 1);

    settling_time_anti = time(settling_index_anti) ...
                       - step_time;

end


%% 7. 打印调节时间结果

fprintf('\n===== Settling Time Comparison =====\n');

if isnan(settling_time_free)
    fprintf('Unlimited PI: Not settled\n');
else
    fprintf('Unlimited PI: %.3f s\n', settling_time_free);
end

if isnan(settling_time_limited)
    fprintf('Limited PI: Not settled\n');
else
    fprintf('Limited PI: %.3f s\n', settling_time_limited);
end

if isnan(settling_time_anti)
    fprintf('Anti-windup PI: Not settled\n');
else
    fprintf('Anti-windup PI: %.3f s\n', settling_time_anti);
end


