#include <zephyr/random/random.h>
#include <zephyr/sys/printk.h>

#include "say_hello.h"


// Settings
static const int32_t sleep_time_ms = 1000;

int main(void)
{
    uint32_t rnd;
    double rnd_float;

    // Do forever
    while (1)
    {
        // Print random number
        rnd = sys_rand32_get();
        rnd_float = (double)rnd / (__UINT32_MAX__ + 1.0);
        printk("Random value: %.3f\r\n", rnd_float);
        
        say_hello();

        // Sleep
        k_msleep(sleep_time_ms);
    }

    return 0;
}