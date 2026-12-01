cmake_minimum_required(VERSION 3.20.0)

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})

project(zp_can_f746)

target_sources(app PRIVATE
    src/main.c

    user/app/can_task.c
    user/app/usb_task.c
    user/app/led_task.c
    user/app/can_protocol.c

    user/drv/can_comm.c
    user/drv/usb_comm.c
)

target_include_directories(app PRIVATE
    user/app
    user/drv
)