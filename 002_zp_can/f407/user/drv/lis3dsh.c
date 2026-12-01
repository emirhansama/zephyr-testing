#include "lis3dsh.h"

#include <errno.h>
#include <stddef.h>
#include <zephyr/kernel.h>
#include <zephyr/drivers/spi.h>

#define LIS3DSH_NODE                           DT_ALIAS(sensor_controller)

static const struct spi_dt_spec lis3dsh_spi = SPI_DT_SPEC_GET(LIS3DSH_NODE, SPI_WORD_SET(8));


static int lis3dsh_read_reg(uint8_t addr, uint8_t *value)
{
    if (value == NULL) {
        return -EINVAL;
    }

    if (!spi_is_ready_dt(&lis3dsh_spi)) {
        return -ENODEV;
    }

    uint8_t tx[2] = {addr | LIS3DSH_READ_MASK, 0};
    uint8_t rx[2] = {0};

    struct spi_buf tx_buf = {
        .buf = tx,
        .len = sizeof(tx)
    };

    struct spi_buf rx_buf = {
        .buf = rx,
        .len = sizeof(rx)
    };

    struct spi_buf_set tx_set = {
        .buffers = &tx_buf,
        .count = 1
    };

    struct spi_buf_set rx_set = {
        .buffers = &rx_buf,
        .count = 1
    };

    int ret = spi_transceive_dt(&lis3dsh_spi, &tx_set, &rx_set);

    if (ret < 0) {
        return ret;
    }

    *value = rx[1];

    return 0;
}


static int lis3dsh_write_reg(uint8_t addr, uint8_t value)
{
    if (!spi_is_ready_dt(&lis3dsh_spi)) {
        return -ENODEV;
    }

    uint8_t tx[2] = {addr, value};

    struct spi_buf tx_buf = {
        .buf = tx,
        .len = sizeof(tx)
    };

    struct spi_buf_set tx_set = {
        .buffers = &tx_buf,
        .count = 1
    };

    return spi_write_dt(&lis3dsh_spi, &tx_set);
}


int lis3dsh_read_id(uint8_t *id)
{
    return lis3dsh_read_reg(LIS3DSH_WHO_AM_I, id);
}


int lis3dsh_init(void)
{
    uint8_t id = 0;

    int ret = lis3dsh_read_id(&id);

    if (ret < 0) {
        return ret;
    }

    if (id != LIS3DSH_DEVICE_ID) {
        return -ENODEV;
    }

    ret = lis3dsh_write_reg(
        LIS3DSH_CTRL_REG5,
        LIS3DSH_BW_50HZ | LIS3DSH_FS_2G
    );

    if (ret < 0) {
        return ret;
    }

    ret = lis3dsh_write_reg(
        LIS3DSH_CTRL_REG4,
        LIS3DSH_ODR_100HZ |
        LIS3DSH_BDU_MASK |
        LIS3DSH_XYZ_ENABLE_MASK
    );

    if (ret < 0) {
        return ret;
    }

    k_msleep(20);

    return 0;
}


int lis3dsh_read_xyz(float *x, float *y, float *z)
{
    if (x == NULL || y == NULL || z == NULL) {
        return -EINVAL;
    }

    uint8_t data[6];

    for (int i = 0; i < 6; i++) {
        int ret = lis3dsh_read_reg(LIS3DSH_OUT_X_L + i, &data[i]);

        if (ret < 0) {
            return ret;
        }
    }

    int16_t raw_x = (int16_t)(((uint16_t)data[1] << 8) | data[0]);
    int16_t raw_y = (int16_t)(((uint16_t)data[3] << 8) | data[2]);
    int16_t raw_z = (int16_t)(((uint16_t)data[5] << 8) | data[4]);

    *x = raw_x * LIS3DSH_SENS_2G;
    *y = raw_y * LIS3DSH_SENS_2G;
    *z = raw_z * LIS3DSH_SENS_2G;

    return 0;
}