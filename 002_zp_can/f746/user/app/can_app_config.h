#ifndef CAN_APP_CONFIG_H
#define CAN_APP_CONFIG_H

#define CAN_ID_ACCEL_X                                  (0x100)
#define CAN_ID_ACCEL_Y                                  (0x101)
#define CAN_ID_ACCEL_Z                                  (0x102)
#define CAN_ID_DISTANCE                                 (0x103)
#define CAN_ID_ALL                                      (0x104)

#define CAN_DLC_FLOAT                                   (4)
#define CAN_DLC_ALL                                     (8)

#define CAN_RX_FILTER_ID                                (0x100)
#define CAN_RX_FILTER_MASK                              (0x7F8)
#define CAN_RX_QUEUE_SIZE                               (8)

#define CAN_TX_TIMEOUT_MS                               (100)
#define CAN_RX_TIMEOUT_MS                               (100)

#define CAN_REQUEST_QUEUE_SIZE                          (8)
#define CAN_RESPONSE_QUEUE_SIZE                         (8)

#define USB_RX_QUEUE_SIZE                               (32)
#define USB_TX_BUFFER_SIZE                              (128)

#define USB_TASK_PERIOD_MS                              (10)
#define CAN_CONTINUOUS_PERIOD_MS                        (500)
#define LED_TASK_PERIOD_MS                              (500)

#define CAN_STACK_SIZE                                  (2048)
#define USB_STACK_SIZE                                  (4096)
#define LED_STACK_SIZE                                  (1024)

#define CAN_TASK_PRIORITY                               (4)
#define USB_TASK_PRIORITY                               (5)
#define LED_TASK_PRIORITY                               (6)

#endif