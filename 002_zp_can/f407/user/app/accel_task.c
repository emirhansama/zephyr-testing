#include <zephyr/kernel.h>
#include "accel_task.h"
#include "can_app_config.h"
#include "sensor_data.h"
#include "lis3dsh.h"
#include <stdbool.h>

void accel_task (void *arg1, void *arg2, void *arg3)
{
    (void)arg1;
    (void)arg2;
    (void)arg3;

    float x, y, z;
    float fx= 0.0f, fy = 0.0f , fz = 0.0f;

    bool initialized = 0;
    
    while (lis3dsh_init() < 0) {
        k_msleep(1000);
    }

    while(1) {
        int ret = lis3dsh_read_xyz(&x, &y, &z);
        
        if(ret == 0) {
            if(!initialized) {
                fx = x;
                fy = y;
                fz = z;

                initialized = true;
            } else {
                fx+= ACCEL_LPF_ALPHA * (x-fx);
                fy+= ACCEL_LPF_ALPHA * (y-fy);
                fz+= ACCEL_LPF_ALPHA * (z-fz);
            }
            
            ret = sensor_data_set_accel(fx, fy, fz);
            
            if (ret < 0) {
                k_msleep(ACCEL_TASK_PERIOD_MS);
                continue;
            }
        }

        k_msleep(ACCEL_TASK_PERIOD_MS);
    }
}