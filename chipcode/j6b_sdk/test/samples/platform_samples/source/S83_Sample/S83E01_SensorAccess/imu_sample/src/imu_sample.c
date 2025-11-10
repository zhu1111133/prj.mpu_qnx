/************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2016-2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/

#include "./common.h"
#include "sensors/sensor.h"

static int ctrlC = 0;


/**
 * @brief exit callback
 *
 * @param sig - signal cause to exit
 */
void abortHandler(int sig)
{
    ctrlC = 1;
}

/**
 * @brief match sensor structure with sensor name
 *
 * @param list - supported sensor list
 * @param name - name to match
 * @return struct sensor* - the matched sensor, null on fail
 */
struct sensor* match_sensor(struct sensor* list[], char *name)
{
    int i = 0;
    struct sensor* sensor;
    pr_debug("func %s enter at line %d\n", __func__, __LINE__);
    if (list == NULL || name == NULL) {
        pr_err("invalid args\n");
        return NULL;
    }
    sensor = list[i++];
    while (sensor != NULL) {
        if (!strcmp(name, sensor->name)) {
            return sensor;
        }
        sensor = list[i++];
    }
    return NULL;
}

/**
 * @brief sensor list current supported
 *
 */
struct sensor *sensors[] = {
    &asm330,
    &iam20685,
    NULL
};

int main(int argc, char **argv)
{
    struct sensor *sensor;
    char *dev = NULL;
    char *name = NULL;
    uint32_t num = 3;
    uint32_t index = 0;
    bool ret = false;

    if (argc < 3) {
        pr_raw(
                "usage: imu_sample /dev/io-spi/spibus/devcs sensorname\n"
                "  e.g.\n"
                "       imu_sample /dev/io-spi/spi0/dev0 asm330\n"
                "       imu_sample /dev/io-spi/spi0/dev1 iam20685\n");
        ret = false;
        goto err;
    }

    dev = argv[1];
    name = argv[2];

    signal(SIGINT, abortHandler);
    signal(SIGTERM, abortHandler);

    sensor = match_sensor(sensors, name);
    if (!sensor) {
        pr_err("sensor <%s> not supported\n", name);
        goto exit;
    }

    // init device (spi init, memory alloc ..)
    if (!(sensor->init != NULL && sensor->init(sensor, dev) == true)) {
        pr_err("sensor init fail\n");
        goto exit;
    }

    // probe the sensor
    if (!(sensor->probe != NULL && sensor->probe(sensor) == true)) {
        pr_err("sensor probe fail\n");
        goto exit;
    }

    // do custom code
    // while (ctrlC == 0) {
    for (index = 0; index < num; index++) {
        // udpate sensor movement data
        if (sensor->update_gryo_accel) {
            ret = sensor->update_gryo_accel(sensor);
            if (ret == false)
            {
                pr_err("sensor update_gryo_accel fail\n");
                goto exit;
            }
        }
        usleep(1000*1000);
    }
exit:
    // release resource
    if (sensor && sensor->release) {
        sensor->release(sensor);
    }
err:
    return ret ? 0 : -1;
}
