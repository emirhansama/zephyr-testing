cmake_minimum_required(VERSION 3.20.0)

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})

project(zp_can_f407)

target_sources(app PRIVATE
    src/main.c

    user/app/accel_task.c
    user/app/distance_task.c
    user/app/led_task.c
    user/app/can_task.c
    user/app/can_protocol.c
    user/app/sensor_data.c

    user/drv/lis3dsh.c
    user/drv/pwm_leds.c
    user/drv/can_comm.c
)

target_include_directories(app PRIVATE
    user/app
    user/drv
)