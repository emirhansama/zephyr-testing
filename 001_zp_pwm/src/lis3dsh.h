#ifndef LIS3DSH_H
#define LIS3DSH_H

#include <stdint.h>

#define LIS3DSH_WHO_AM_I                       (0x0F)
#define LIS3DSH_DEVICE_ID                      (0x3F)
#define LIS3DSH_READ_MASK                      (0x80)

#define LIS3DSH_CTRL_REG4                      (0x20)
#define LIS3DSH_CTRL_REG5                      (0x24)

#define LIS3DSH_ODR_100HZ                      (0x60)
#define LIS3DSH_BDU_MASK                       (0x08)
#define LIS3DSH_XYZ_ENABLE_MASK                (0x07)

#define LIS3DSH_BW_50HZ                        (0xC0)
#define LIS3DSH_FS_2G                          (0x00)

#define LIS3DSH_OUT_X_L                        (0x28)

#define LIS3DSH_SENS_2G                        (0.000060f)

int lis3dsh_read_id(uint8_t *id);
int lis3dsh_init(void);
int lis3dsh_read_xyz(float *x, float *y, float *z);

#endif