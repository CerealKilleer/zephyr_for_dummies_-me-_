// SPDX-License-Identifier: GPL-3.0-or-later //
#include <stdio.h>
#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/uart.h>

#define WHITE_LED_TIMEOUT_MS 500
#define RED_LED_TIMEOUT_MS 1000

BUILD_ASSERT(DT_NODE_HAS_COMPAT(DT_CHOSEN(zephyr_console), zephyr_cdc_acm_uart),
	     "Console device is not ACM CDC UART device");

K_SEM_DEFINE(leds_sem, 0, 1);

struct led {
	const struct gpio_dt_spec color_led;
	uint32_t cnt;
};

void blink_once(const struct gpio_dt_spec *led, uint16_t timeout)
{
	gpio_pin_toggle_dt(led);
	k_msleep(WHITE_LED_TIMEOUT_MS);
}

void blink_white_task(void)
{
	static struct led white_led = {
		.color_led = GPIO_DT_SPEC_GET(DT_NODELABEL(white_led), gpios),
		.cnt = 0
	};

	if (!gpio_is_ready_dt(&white_led.color_led)) {
		return;
	}

	if (gpio_pin_configure_dt(&white_led.color_led, GPIO_OUTPUT_INACTIVE) < 0) {
		return;
	}

	while (1) {
		white_led.cnt += 1;
		if (white_led.cnt == 5) {
			white_led.cnt = 0;
			k_sem_give(&leds_sem);
		}
		blink_once(&white_led.color_led, WHITE_LED_TIMEOUT_MS);
		blink_once(&white_led.color_led, WHITE_LED_TIMEOUT_MS);
	}
}

void blink_red_task(void)
{
	static struct led red_led = {
		.color_led = GPIO_DT_SPEC_GET(DT_NODELABEL(red_led), gpios),
		.cnt = 0
	};

	if (!gpio_is_ready_dt(&red_led.color_led)) {
		return;
	}

	if (gpio_pin_configure_dt(&red_led.color_led, GPIO_OUTPUT_INACTIVE) < 0) {
		return;
	}

	while (1) {
		k_sem_take(&leds_sem, K_FOREVER);
		blink_once(&red_led.color_led, RED_LED_TIMEOUT_MS);
		blink_once(&red_led.color_led, 0);
	}
}

int main(void)
{
	const struct device *const dev = DEVICE_DT_GET(DT_CHOSEN(zephyr_console));
	uint32_t dtr;

	while (1) {
		printf("Holi :)\n");
		k_msleep(1000);
	}
}

K_THREAD_DEFINE(blink_white_id, 4000, blink_white_task, NULL, NULL, NULL, 5, 0, 0);
K_THREAD_DEFINE(blink_red_id, 4000, blink_red_task, NULL, NULL, NULL, 5, 0, 0);
