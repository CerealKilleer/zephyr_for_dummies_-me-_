#include <stdio.h>
#include <zephyr/kernel.h>
#include <zephyr/drivers/adc.h>

#include <zephyr/drivers/pwm.h>

// Settings
static const int32_t sleep_time_ms = 100;

// Get Devicetree configurations
#define MY_ADC_CH DT_ALIAS(my_adc_channel)
static const struct device *adc = DEVICE_DT_GET(DT_ALIAS(my_adc));
static const struct adc_channel_cfg adc_ch = ADC_CHANNEL_CFG_DT(MY_ADC_CH);

// configure the pwm channel
#define PWM_PERIOD_NS PWM_USEC(1000U)
static const struct pwm_dt_spec pwm_led0 = PWM_DT_SPEC_GET(DT_ALIAS(pwm_led0));

int main(void)
{
    int ret;
    uint16_t buf;
    uint16_t val_mv;
    int32_t vref_mv;

    // Get Vref (mV) from Devicetree property
    vref_mv = DT_PROP(MY_ADC_CH, zephyr_vref_mv);

    // Buffer and options for ADC (defined in adc.h)
    struct adc_sequence seq = {
        .channels = BIT(adc_ch.channel_id),
        .buffer = &buf,
        .buffer_size = sizeof(buf),
        .resolution = DT_PROP(MY_ADC_CH, zephyr_resolution)};

    // Make sure that the ADC was initialized
    if (!device_is_ready(adc))
    {
        printk("ADC peripheral is not ready\r\n");
        return 0;
    }

    // Make sure that the PWM was initialized
    if (!pwm_is_ready_dt(&pwm_led0))
    {
        printk("ERROR: PWM device is not ready\r\n");
        return 0;
    }

    // Configure ADC channel
    ret = adc_channel_setup(adc, &adc_ch);
    if (ret < 0)
    {
        printk("Could not set up ADC\r\n");
        return 0;
    }

    // Do forever
    while (1)
    {

        // Sample ADC - read
        ret = adc_read(adc, &seq);
        if (ret < 0)
        {
            printk("Could not read ADC: %d\r\n", ret);
            continue;
        }

        // mmmmmm
        uint32_t max_adc_val = (1U <<    seq.resolution) - 1U;
        uint32_t pulse_ns = ((uint64_t)buf * PWM_PERIOD_NS) / max_adc_val;

        ret = pwm_set_dt(&pwm_led0, PWM_PERIOD_NS, pulse_ns);
        printk("pwm_set_dt ret=%d, pulse_ns=%u\n", ret, pulse_ns);

        if (ret)
        {
            printk("ERROR: %d failed to set pulse width\r\n", ret);
        }

        // Calculate ADC value (mV)
        val_mv = (uint32_t)buf * vref_mv / (1 << seq.resolution);

        // Print ADC value
        printk(" ADC Raw: %u    mV: %u    duty:%lu%%\r\n", buf, val_mv, (pulse_ns * 100) / PWM_PERIOD_NS);

        // Sleep
        k_msleep(sleep_time_ms);
    }

    return 0;
}