#include <stdio.h>
#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>

static const int32_t blink_sleep_ms = 500;
static const int32_t print_sleep_ms = 700;

#define BLINK_THREAD_STACK_SIZE 256

K_THREAD_STACK_DEFINE(blink_stack, BLINK_THREAD_STACK_SIZE);

static struct k_thread blink_thread;

const struct gpio_dt_spec led =
    GPIO_DT_SPEC_GET(DT_ALIAS(my_led_red), gpios);


void blink_thread_start(void *arg_1, void *arg_2, void *arg_3)
{
    int ret;
    int state = 0;

    printk("Blink thread started\r\n");

    while (1) {
        state = !state;

        printk("Setting LED: %d\r\n", state);

        ret = gpio_pin_set_dt(&led, state);

        if (ret < 0) {
            printk("Error: could not toggle pin: %d\r\n", ret);
        }

        k_msleep(blink_sleep_ms);
    }
}

int main(void)
{
    int ret;
    k_tid_t blink_tid;

    if (!gpio_is_ready_dt(&led)) {
        printk("Error: GPIO pin not ready\r\n");
        return 0;
    }

    ret = gpio_pin_configure_dt(&led, GPIO_OUTPUT);

    if (ret < 0) {
        printk("Error: Could not configure GPIO\r\n");
        return 0;
    }

    blink_tid = k_thread_create(
        &blink_thread,
        blink_stack,
        K_THREAD_STACK_SIZEOF(blink_stack),
        blink_thread_start,
        NULL,
        NULL,
        NULL,
        7,
        0,
        K_NO_WAIT
    );

    while (1) {
        printk("Hello\r\n");
        k_msleep(print_sleep_ms);
    }

    return 0;
}