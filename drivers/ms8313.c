#include "zephyr/devicetree.h"
#include "zephyr/sys/util.h"
#include <sys/errno.h>
#define DT_DRV_COMPAT ms8313

#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/pwm.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(ms8313, CONFIG_LOG_DEFAULT_LEVEL);

struct ms8313_config {
    int num_pwms;
    const struct pwm_dt_spec *pwms;
};

static int ms8313_init(const struct device *dev)
{
    const struct ms8313_config *config = dev->config;
    int i;

    if (!config->num_pwms) {
        LOG_ERR("%s: no PWM found (DT child nodes missing", dev->name);
        return -ENODEV;
    }

    for (i = 0; i < config->num_pwms; i++) {
        const struct pwm_dt_spec *pwm = &config->pwms[i];

        if (!device_is_ready(pwm->dev)) {
            LOG_ERR("%s: pwm device not ready", pwm->dev->name);
            return -ENODEV;
        }
    }

    return 0;
}

#define MS8313_PWM_DEVICE(id)                                       \
                                                                    \
static const struct pwm_dt_spec ms8313_pwm_##id[] = {               \
    DT_INST_FOREACH_CHILD_SEP(id, PWM_DT_SPEC_GET, (,))             \
};                                                                  \
                                                                    \
static const struct ms8313_config ms8313_config_##id = {            \
    .num_pwms = ARRAY_SIZE(ms8313_pwm_##id),                        \
    .pwms = ms8313_pwm_##id,                                        \
};                                                                  \
                                                                    \
DEVICE_DT_INST_DEFINE(id, &ms8313_init,                             \
                      PM_DEVICE_DT_INST_GET(id), NULL,              \
                      &ms8313_config_##id, POST_KERNEL,             \
                      CONFIG_KERNEL_INIT_PRIORITY_DEVICE, NULL);

DT_INST_FOREACH_STATUS_OKAY(MS8313_PWM_DEVICE)
