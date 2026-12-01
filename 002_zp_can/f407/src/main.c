#include <zephyr/kernel.h>
#include "accel_task.h"
#include "led_task.h"
#include "can_task.h"
#include "distance_task.h"
#include "can_app_config.h"

K_THREAD_STACK_DEFINE(accel_stack, ACCEL_STACK_SIZE);
K_THREAD_STACK_DEFINE(led_stack, LED_STACK_SIZE);
K_THREAD_STACK_DEFINE(dist_stack, DIST_STACK_SIZE);
K_THREAD_STACK_DEFINE(can_stack, CAN_STACK_SIZE);

static struct k_thread accel_thread;
static struct k_thread dist_thread;
static struct k_thread led_thread;
static struct k_thread can_thread;

int main(void) 
{
    k_thread_create(&accel_thread, accel_stack, K_THREAD_STACK_SIZEOF(accel_stack), accel_task, NULL, NULL, NULL, ACCEL_TASK_PRIORITY, 0, K_NO_WAIT);
    k_thread_create(&dist_thread, dist_stack, K_THREAD_STACK_SIZEOF(dist_stack), distance_task, NULL, NULL, NULL, DIST_TASK_PRIORITY, 0, K_NO_WAIT);
    k_thread_create(&can_thread, can_stack, K_THREAD_STACK_SIZEOF(can_stack), can_task, NULL, NULL, NULL, CAN_TASK_PRIORITY, 0, K_NO_WAIT);
    k_thread_create(&led_thread, led_stack, K_THREAD_STACK_SIZEOF(led_stack), led_task, NULL, NULL, NULL, LED_TASK_PRIORITY, 0, K_NO_WAIT);

    return 0;
}