#ifndef USB_COMM_H
#define USB_COMM_H

#include <stdint.h>

int usb_comm_init(void);
int usb_comm_send(const char *text);
int usb_comm_receive(uint8_t *data);

#endif