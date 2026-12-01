#ifndef CAN_COMM_H
#define CAN_COMM_H

#include <stdint.h>
#include <zephyr/drivers/can.h>

int can_comm_init(void);

int can_comm_send(uint16_t id, const uint8_t *data, uint8_t dlc);

int can_comm_receive(struct can_frame *frame);

#endif