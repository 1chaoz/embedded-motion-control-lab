# STM32 GPIO 实验 · Day 8–9

在 STM32F103C8T6 开发板上，用板载 LED 验证 GPIO 输出，再用 PA0 输入实现下降沿检测和 20 ms 非阻塞消抖。

## 实验环境

- 使用 STM32F103C8T6 开发板、ST-Link 和公对公杜邦线。
- 使用 STM32CubeMX 配置外设，STM32CubeIDE 编译调试，STM32 HAL 操作 GPIO。
- 通过 SWD 调试，在 CubeMX 中将 `SYS → Debug` 设为 `Serial Wire`。

## Day 8 · GPIO 输出与 LED 闪烁

在 CubeMX 中将 `PC13` 设为 `GPIO_Output`，选择推挽输出（`Output Push Pull`）、无上下拉（`No pull-up and no pull-down`）、低速（`Low`），初始输出电平设为高。本实验使用的板载蓝色 LED 在 PC13 输出低电平时点亮。

生成代码后，在 `Core/Src/main.c` 的 `while (1)` 循环内，将下面两行放在 `/* USER CODE BEGIN 3 */` 区域。复现示例每 500 ms 切换一次电平。

```c
HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_13);
HAL_Delay(500);
```

编译后通过 ST-Link 烧录。调试器停在 `main()` 时，点击 **Resume** 运行程序。

代码编译通过，实机上的板载 LED 持续闪烁。

## Day 9 · GPIO 输入、下降沿检测与消抖

沿用 Day 8 的工程。在 CubeMX 中将 `PA0` 设为 `GPIO_Input`，开启内部上拉（`Pull-up`），然后重新生成代码。用杜邦线临时连接开发板上的 `A0`（PA0）和 `GND` 来模拟按键。

| 操作 | PA0 电平 | HAL 读取结果 |
| --- | --- | --- |
| 杜邦线断开（松开） | 高 | `GPIO_PIN_SET` |
| 接到 GND（按下） | 低 | `GPIO_PIN_RESET` |

### 从电平读取到消抖

1. **验证输入。** 先让 LED 跟随输入，实测接上 GND 时亮、拔开时灭。
2. **检测下降沿。** 记录上一轮的输入电平。在状态从高变低时切换 LED。实测插拔杜邦线时偶尔出现多次切换，符合接触抖动的表现。
3. **确认稳定状态。** 每次读到原始电平变化，就记录变化时刻。电平持续 20 ms 后更新稳定状态，只有稳定变为低电平时才切换 LED。

### 最终程序

把初始化代码放在 `MX_GPIO_Init()` 之后的 `/* USER CODE BEGIN 2 */` 区域。实测时从 A0 断开的状态启动程序。

```c
const uint32_t debounce_ms = 20U;

GPIO_PinState stable_state = HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0);
GPIO_PinState last_raw_state = stable_state;
uint32_t last_change_ms = HAL_GetTick();
```

在 `while (1)` 内，用下列代码替换 `/* USER CODE BEGIN 3 */` 区域里原先的闪灯或下降沿代码。

```c
GPIO_PinState raw_state = HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0);
uint32_t now_ms = HAL_GetTick();

// 每次原始电平变化时，重新计时。
if (raw_state != last_raw_state)
{
    last_raw_state = raw_state;
    last_change_ms = now_ms;
}

// 电平持续达到消抖时间后，确认这次状态变化。
if (raw_state != stable_state &&
    (now_ms - last_change_ms) >= debounce_ms)
{
    stable_state = raw_state;

    if (stable_state == GPIO_PIN_RESET)
    {
        HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_13);
    }
}
```

`HAL_GetTick()` 提供毫秒计数。计时期间，`while (1)` 继续读取 GPIO。接通时确认一次稳定下降沿，保持接通期间电平不变，拔开后确认稳定高电平，为下一次接通做准备。

### 实机验证

| 操作 | 蓝色 LED |
| --- | --- |
| A0 接上 GND | 切换一次 |
| 保持接通约 1 秒 | 保持当前状态 |
| 拔开 A0 | 保持当前状态 |
| 再次接上 GND | 再切换一次 |

调试时曾遇到 `Setup exceptions` 启动报错。本次结束旧会话并重新启动调试，等程序停在 `main()` 后点击 **Resume**，恢复了运行。
