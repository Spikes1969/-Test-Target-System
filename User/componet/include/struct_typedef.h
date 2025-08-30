#ifndef STRUCT_TYPEDEF_H
#define STRUCT_TYPEDEF_H

/* 基础数据类型别名 */
typedef signed char         int8_t;
typedef signed short int    int16_t;
typedef signed int          int32_t;
typedef unsigned char       uint8_t;
typedef unsigned short int  uint16_t;
typedef unsigned int        uint32_t;
typedef float               fp32;
typedef double              fp64;
typedef bool                bool_t;

#define PI 3.1415926535f

/* 电机反馈数据结构体 */
typedef struct
{
    uint16_t ecd;           // 编码器原始值, 范围: 0~8191
    int16_t  speed_rpm;     // 转速 (rpm)
    int16_t  given_current; // 实际转矩电流
    uint8_t  temperate;     // 电机温度
    uint16_t last_ecd;      // 上一次的编码器值
} motor_measure_t;

#endif
