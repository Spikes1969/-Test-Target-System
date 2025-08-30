#include "motor.h"
#include "bsp_fdcan.h"
#include <math.h>

// 注意：此文件中不再定义全局对象 g_target_controller 和 g_target_state
// 它们由 start_task.cpp 统一管理

// =================================================================
//          TargetController 类实现
// =================================================================

void TargetController::init(void) {
    bsp_can_init();
    m3508_motor.init();
    gm6020_motor.init();

    state.rotation_mode = ROTATION_MODE_STOP;
    state.linear_state.is_moving = false;
    state.linear_state.direction = DIR_FORWARD;
    state.linear_state.total_ecd = 0;
    this->update_feedback(); 
    state.linear_state.last_ecd = m3508_motor.motor_measure->ecd;
    time_s = 0.0f;
}

void TargetController::run(void) {
    this->update_feedback();
    this->update_state_machine();
    this->execute_control();
}

void TargetController::update_feedback(void) {
    time_s += 0.001f;
    uint16_t current_ecd = m3508_motor.motor_measure->ecd;
    int16_t diff = current_ecd - state.linear_state.last_ecd;
    if (diff < -4096) diff += 8192;
    else if (diff > 4096) diff -= 8192;
    state.linear_state.total_ecd += diff;
    state.linear_state.last_ecd = current_ecd;
}

void TargetController::update_state_machine(void) {
#if (TARGET_DEBUG_MODE == 1)
    this->state.linear_state.is_moving = true;
    this->state.rotation_mode = ROTATION_MODE_CONST_HIGH;
#else
    extern Target_State_t g_target_state;
    this->state.rotation_mode = g_target_state.rotation_mode;
    this->state.linear_state.is_moving = g_target_state.linear_state.is_moving;
#endif

    if (this->state.linear_state.is_moving) {
        if (state.linear_state.total_ecd >= LINEAR_SW_LIMIT_MAX) state.linear_state.direction = DIR_BACKWARD;
        else if (state.linear_state.total_ecd <= LINEAR_SW_LIMIT_MIN) state.linear_state.direction = DIR_FORWARD;
        m3508_motor.speed_set = 500.0f * state.linear_state.direction;
    } else {
        m3508_motor.speed_set = 0.0f;
    }

    switch (this->state.rotation_mode) {
        case ROTATION_MODE_STOP:       gm6020_motor.speed_set = 0.0f; break;
        case ROTATION_MODE_CONST_LOW:  gm6020_motor.speed_set = 2.0f; break;
        case ROTATION_MODE_CONST_HIGH: gm6020_motor.speed_set = 4.0f; break;
        case ROTATION_MODE_SIN_WAVE:   gm6020_motor.speed_set = 10.0f * sinf(2.0f * PI * 0.5f * time_s); break;
        case ROTATION_MODE_DEBUG_AUTO: gm6020_motor.speed_set = 40.0f * sinf(2.0f * PI * 0.2f * time_s); break;
    }
    
    // 同步内部状态到全局状态
    extern Target_State_t g_target_state;
    g_target_state = this->state;
}

void TargetController::execute_control(void) {
    m3508_motor.speed_control();
    gm6020_motor.speed_control();
    can_send_m3508_current((int16_t)m3508_motor.current_set, 0, 0, 0);
    can_send_gm6020_voltage((int16_t)gm6020_motor.voltage_set, 0, 0, 0);
}

// =================================================================
//          底层电机驱动类实现
// =================================================================
void M3508_Motor::init(void) { this->init_pid_param(); }
void M3508_Motor::init_pid_param(void) {
    const fp32 pid[6] = {M3508_SPEED_PID_KP, M3508_SPEED_PID_KI, M3508_SPEED_PID_KD, 0, M3508_SPEED_PID_MAX_IOUT, M3508_SPEED_PID_MAX_OUT};
    pid_speed.init(PID_SPEED, pid, &this->speed, &this->speed_set, 0);
}
void M3508_Motor::speed_control(void) {
    this->motor_measure = get_m3508_motor_measure_point();
    this->speed = this->motor_measure->speed_rpm;
    this->current_set = this->pid_speed.pid_calc();
}

void GM6020_Motor::init(void) { this->init_pid_param(); }
void GM6020_Motor::init_pid_param(void) {
    const fp32 pid[6] = {GM6020_SPEED_PID_KP, GM6020_SPEED_PID_KI, GM6020_SPEED_PID_KD, 0, GM6020_SPEED_PID_MAX_IOUT, GM6020_SPEED_PID_MAX_OUT};
    pid_speed.init(PID_SPEED, pid, &this->speed, &this->speed_set, 0);
}
void GM6020_Motor::speed_control(void) {
    this->motor_measure = get_gm6020_motor_measure_point();
    this->speed = this->motor_measure->speed_rpm;
    this->voltage_set = this->pid_speed.pid_calc();
}
// created by YYH on 2025

