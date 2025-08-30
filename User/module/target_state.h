#ifndef TARGET_STATE_H
#define TARGET_STATE_H

#include "struct_typedef.h"

// =================================================================
//                  顶层模式控制宏
// =================================================================
// 设置为 1: 编译为本地调试模式。程序将自动运行，忽略所有蓝牙指令。
// 设置为 0: 编译为蓝牙遥控模式。程序将响应蓝牙指令。
#define TARGET_DEBUG_MODE 1


// =================================================================
//                  平移机构 (M3508)
// =================================================================
#define LINEAR_SW_LIMIT_MAX 400000
#define LINEAR_SW_LIMIT_MIN -400000
 
typedef enum {
    DIR_FORWARD = 1,
    DIR_BACKWARD = -1
} Linear_Direction_e;

typedef struct {
    bool_t is_moving;
    Linear_Direction_e direction;
    int32_t total_ecd;
    uint16_t last_ecd;
} Linear_State_t;


// =================================================================
//                  旋转机构 (GM6020)
// =================================================================
typedef enum {
    ROTATION_MODE_STOP = 0,
    ROTATION_MODE_CONST_LOW,
    ROTATION_MODE_CONST_HIGH,
    ROTATION_MODE_SIN_WAVE,
    ROTATION_MODE_DEBUG_AUTO // 调试模式下的自动旋转
} Rotation_Mode_e;


// =================================================================
//                  标靶整体状态
// =================================================================
typedef struct {
    // 注意：移除了 control_source，因为它现在由编译时宏决定
    Rotation_Mode_e rotation_mode;
    Linear_State_t  linear_state;
} Target_State_t;

#endif // TARGET_STATE_H

