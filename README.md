# GD32F407VET6 FreeRTOS Project

GD32F407VET6 开发板 FreeRTOS 实验项目，基于标准库开发。

## 📁 项目结构

```
├── Core/                          # 核心代码
│   ├── Inc/                       # 核心头文件
│   │   ├── gd32f4xx_it.h         # 中断服务程序头文件
│   │   ├── gd32f4xx_libopt.h     # 库配置文件
│   │   └── systick.h             # SysTick 头文件
│   └── Src/                       # 核心源文件
│       ├── main.c                # 主程序入口
│       ├── gd32f4xx_it.c         # 中断服务程序实现
│       └── systick.c             # SysTick 实现
├── Drivers/                       # 驱动库
│   ├── CMSIS/                     # ARM CMSIS 核心支持
│   │   ├── Include/              # 内核头文件
│   │   │   ├── core_cm4.h        # Cortex-M4 内核头文件
│   │   │   ├── gd32f4xx.h        # GD32F4xx 寄存器定义
│   │   │   └── system_gd32f4xx.h # 系统初始化头文件
│   │   └── Source/               # 内核源文件
│   │       └── system_gd32f4xx.c # 系统初始化
│   └── GD32F4xx_standard_peripheral/  # GD32 标准外设库
│       ├── Include/              # 外设头文件
│       └── Source/               # 外设源文件
├── Middleware/                    # 中间件
│   └── FreeRTOS/                  # FreeRTOS 实时操作系统
│       ├── Source/               # FreeRTOS 源码
│       │   ├── include/          # FreeRTOS 头文件
│       │   ├── portable/         # 移植层
│       │   │   ├── MemMang/      # 内存管理
│       │   │   └── RVDS/ARM_CM4F/ # Cortex-M4F 移植
│       │   └── *.c               # 核心源文件
│       └── CMSIS_RTOS/           # CMSIS-RTOS 封装层
├── Hardware/                      # 硬件抽象层 (BSP)
│   ├── delay/                    # 延时驱动
│   ├── usart/                    # 串口驱动
│   ├── sys/                      # 系统相关
│   └── shell/                    # 命令行接口
├── Board_Support/                 # 开发板支持包
│   └── gd32f407v_start.c/h       # 开发板初始化
├── Third_Party/                   # 第三方库
│   ├── efsl/                     # 嵌入式文件系统
│   └── fat_fs/                   # FAT 文件系统
├── Project/                       # 工程文件
│   └── MDK-ARM/                  # Keil MDK 工程
│       └── *.uvprojx             # Keil 工程文件
└── README.md                      # 项目说明文档
```

## 🔧 开发环境

- **IDE**: Keil MDK-ARM V5.06 或更高版本
- **芯片**: GD32F407VET6 (Cortex-M4F, 168MHz)
- **调试器**: J-Link / DAP-Link / ST-Link
- **RTOS**: FreeRTOS V10.2.0

## 📋 硬件资源

- **主频**: 168MHz (外部8MHz晶振)
- **Flash**: 512KB
- **SRAM**: 192KB (128KB + 64KB CCM)
- **LED**: PB4 (低电平点亮)

## 🚀 快速开始

### 1. 编译项目

1. 打开 `Project/MDK-ARM/GD32F407demo.uvprojx`
2. 点击 Build 按钮或按 F7 编译

### 2. 烧录程序

1. 连接调试器到开发板
2. 点击 Download 按钮或按 F8 烧录

### 3. 运行

复位开发板，观察 LED 闪烁效果。

## 📖 功能说明

### 当前实现的功能

- ✅ FreeRTOS 多任务调度
- ✅ LED 闪烁任务 (Task1: 1000ms, Task2: 2500ms)
- ✅ SysTick 系统滴答

### 任务优先级

| 任务名 | 优先级 | 堆栈大小 | 功能 |
|--------|--------|----------|------|
| start_task | 1 | 128 | 初始化任务，创建其他任务后删除自身 |
| LED1_TASK | 3 | 50 | LED 闪烁任务，间隔 1000ms |
| LED2_TASK | 4 | 50 | LED 闪烁任务，间隔 2500ms |

## ⚙️ FreeRTOS 配置

主要配置参数 (`FreeRTOSConfig.h`):

```c
#define configUSE_PREEMPTION            1       // 抢占式调度
#define configCPU_CLOCK_HZ              168000000
#define configTICK_RATE_HZ              1000    // 1ms 时钟节拍
#define configMAX_PRIORITIES            32      // 最大优先级数
#define configTOTAL_HEAP_SIZE           (75*1024) // 堆大小 75KB
#define configUSE_MUTEXES               1       // 使用互斥量
#define configUSE_COUNTING_SEMAPHORES   1       // 使用计数信号量
#define configUSE_TIMERS                1       // 使用软件定时器
```

## 📝 更新日志

- **V1.0.0** (2022-04-01)
  - 初始版本
  - 实现 FreeRTOS 多任务 LED 闪烁

## 📄 许可证

本项目仅供学习参考使用。

## 🔗 相关链接

- [GD32 官网](https://www.gd32mcu.com/)
- [FreeRTOS 官网](https://www.freertos.org/)
