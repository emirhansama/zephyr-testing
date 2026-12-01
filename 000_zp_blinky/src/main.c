#include <zephyr/kernel.h>
#include "blink_threads.h"

#define STACK_SIZE                              (1024)
#define THREAD_PRIORITY                         (5)

K_THREAD_STACK_DEFINE(led1_stack, STACK_SIZE);
K_THREAD_STACK_DEFINE(led2_stack, STACK_SIZE);
K_THREAD_STACK_DEFINE(led3_stack, STACK_SIZE);

static struct k_thread led1_tcb;
static struct k_thread led2_tcb;
static struct k_thread led3_tcb;


int main(void)
{
    k_thread_create(&led1_tcb, led1_stack, K_THREAD_STACK_SIZEOF(led1_stack), led1_thread, NULL, NULL, NULL, K_PRIO_PREEMPT(THREAD_PRIORITY), 0, K_NO_WAIT);
    k_thread_create(&led2_tcb, led2_stack, K_THREAD_STACK_SIZEOF(led2_stack), led2_thread, NULL, NULL, NULL, K_PRIO_PREEMPT(THREAD_PRIORITY), 0, K_NO_WAIT);
    k_thread_create(&led3_tcb, led3_stack, K_THREAD_STACK_SIZEOF(led3_stack), led3_thread, NULL, NULL, NULL, K_PRIO_PREEMPT(THREAD_PRIORITY), 0, K_NO_WAIT);

    return 0;
}