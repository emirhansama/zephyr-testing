#include <zephyr/kernel.h>

#include "can_app_config.h"
#include "can_task.h"
#include "usb_task.h"
#include "led_task.h"

K_THREAD_STACK_DEFINE(can_stack, CAN_STACK_SIZE);
K_THREAD_STACK_DEFINE(usb_stack, USB_STACK_SIZE);
K_THREAD_STACK_DEFINE(led_stack, LED_STACK_SIZE);

static struct k_thread can_thread;
static struct k_thread usb_thread;
static struct k_thread led_thread;

int main(void)
{
	k_thread_create(&can_thread, can_stack, K_THREAD_STACK_SIZEOF(can_stack), can_task, NULL, NULL, NULL, CAN_TASK_PRIORITY, 0, K_NO_WAIT);
	k_thread_create(&usb_thread, usb_stack, K_THREAD_STACK_SIZEOF(usb_stack), usb_task, NULL, NULL, NULL, USB_TASK_PRIORITY, 0, K_NO_WAIT);
	k_thread_create(&led_thread, led_stack, K_THREAD_STACK_SIZEOF(led_stack), led_task, NULL, NULL, NULL, LED_TASK_PRIORITY, 0, K_NO_WAIT);

	return 0;
}