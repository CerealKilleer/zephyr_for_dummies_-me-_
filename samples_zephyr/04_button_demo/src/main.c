#include <stdio.h>
#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>

// settings
static const int32_t sleep_time_ms = 100;
static const struct gpio_dt_spec btn = GPIO_DT_SPEC_GET(DT_ALIAS(my_button), gpios);
static const struct gpio_dt_spec btn_led = GPIO_DT_SPEC_GET(DT_ALIAS(my_led), gpios);

int main(void)
{

    int ret;
    int state;

    if (!gpio_is_ready_dt(&btn))
    {
        printk("ERROR: button not ready\r\n");
        return 0;
    }

    if (!gpio_is_ready_dt(&btn_led))
    {
        printk("ERROR: LED not ready\r\n");
        return 0;
    }

    // set the button as input
    ret = gpio_pin_configure_dt(&btn, GPIO_INPUT);

    if (ret < 0)
    {
        return 0;
    }

    // set the led as output
    ret = gpio_pin_configure_dt(&btn_led, GPIO_OUTPUT);

    if (ret < 0)
    {
        return 0;
    }

    // print out the flags
    // printk("Button spec flags: 0x%x\r\n", btn.dt_flags);

    while (true)
    {

        state = gpio_pin_get_dt(&btn);

        if (state < 0)
        {
            printk("ERROR %d: Failed to read button pin\r\n", state);
        }
        else
        {
            printk("button state %d\r\n", state);
            ret = gpio_pin_set_dt(&btn_led, state);

            if (ret < 0)
            {
                return 0;
            }
        }

        k_msleep(sleep_time_ms);
    }

    return 0;
}