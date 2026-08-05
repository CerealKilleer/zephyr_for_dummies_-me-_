#include <stdio.h>
#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>

// Settings
static const int32_t sleep_time_ms = 1000;
static const struct gpio_dt_spec led1 = GPIO_DT_SPEC_GET(DT_ALIAS(my_led_green), gpios);
static const struct gpio_dt_spec led2 = GPIO_DT_SPEC_GET(DT_ALIAS(my_led_red), gpios);


int main(void)
{
	int ret1;
	int ret2;
	int state = 0;

	// Make sure that the GPIO was initialized
	if (!gpio_is_ready_dt(&led1)) {
		return 0;
	}

	if (!gpio_is_ready_dt(&led2)) {
		return 0;
	}

	// Set the GPIO as output
	ret1 = gpio_pin_configure_dt(&led1, GPIO_OUTPUT);
	if (ret1 < 0) {
		return 0;
	}

	ret2 = gpio_pin_configure_dt(&led2, GPIO_OUTPUT);
	if (ret2 < 0) {
		return 0;
	}

	// Do forever
	while (1) {

		// Change the state of the pin and print
		state = !state;
		printk("LED state: %d\r\n", state);
		
		// Set pin state
		ret1 = gpio_pin_set_dt(&led1, state);
		if (ret1 < 0) {
			return 0;
		}

		ret2 = gpio_pin_set_dt(&led2, !state);
		if (ret2 < 0) {
			return 0;
		}

		// Sleep
		k_msleep(sleep_time_ms);
	}

	return 0;
}