# 如何更新 Keil 工程路径

由于项目目录结构已经优化，需要更新 Keil 工程中的头文件路径和文件引用。

## 步骤

### 1. 打开工程

打开 `Project/MDK-ARM/GD32F407demo.uvprojx`

### 2. 更新头文件包含路径

在 Keil 中：
1. 点击 **Options for Target** (魔术棒图标)
2. 选择 **C/C++** 选项卡
3. 在 **Include Paths** 中更新为以下路径：

```
../../Core/Inc
../../Drivers/CMSIS/Include
../../Drivers/GD32F4xx_standard_peripheral/Include
../../Middleware/FreeRTOS/Source/include
../../Middleware/FreeRTOS/Source/portable/RVDS/ARM_CM4F
../../Middleware/FreeRTOS/CMSIS_RTOS
../../Hardware/delay
../../Hardware/usart
../../Hardware/sys
../../Hardware/shell
../../Board_Support
```

### 3. 更新文件引用

在 Project 窗口中，需要重新添加文件到对应的组：

| 组名 | 文件路径 |
|------|----------|
| Core | ../../Core/Src/main.c |
|      | ../../Core/Src/gd32f4xx_it.c |
|      | ../../Core/Src/systick.c |
| Drivers/CMSIS | ../../Drivers/CMSIS/Source/system_gd32f4xx.c |
| Drivers/StdPeriph | ../../Drivers/GD32F4xx_standard_peripheral/Source/*.c |
| Middleware/FreeRTOS | ../../Middleware/FreeRTOS/Source/*.c |
|                     | ../../Middleware/FreeRTOS/Source/portable/MemMang/heap_4.c |
|                     | ../../Middleware/FreeRTOS/Source/portable/RVDS/ARM_CM4F/port.c |
| Hardware | ../../Hardware/delay/delay.c |
|          | ../../Hardware/usart/usart.c |
|          | ../../Hardware/sys/sys.c |
|          | ../../Hardware/shell/*.c |
| Board_Support | ../../Board_Support/gd32f407v_start.c |

### 4. 删除旧文件引用

删除旧的文件引用（来自 USER、SYSTEM、Utilities 等目录）。

### 5. 重新编译

按 F7 重新编译项目。
