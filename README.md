# 6dof-robotic-arm
六自由度舵机机械臂，基于STM32单片机开发，实现关节联动、抓取、轨迹复现，用于嵌入式学习与竞赛练习。

## 硬件
 6路 PWM 舵机
 PS2 无线手柄
 STM32 主控，可移植到 51、ESP32
 舵机驱动板、电源、机械支架

## 功能
 PS2 手柄实时控制六个关节
 舵机角度限幅保护，防止机械卡死
 角度与 PWM 脉冲转换
 点位保存、简单轨迹回放
 多关节协同控制

## 实现思路
使用 STM32 HAL 库，定时器输出 PWM 驱动舵机，串口读取手柄摇杆与按键数据，完成机械臂控制。后续可拓展逆运动学、视觉抓取等功能。

## 文件结构
├── main.c
├── README.md
├── images
└── video

## 开发环境
 Keil MDK5
 STM32 HAL 库
 C 语言
## 演示视频
[机械臂功能演示视频]（https://gitee.com/hgb/6dof-robotic-arm/raw/master/video/f118d99f6a069e790b629f4cc55ec7ea.mp4）
