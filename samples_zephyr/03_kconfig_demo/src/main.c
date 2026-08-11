#include <zephyr/random/random.h>
#include <zephyr/sys/printk.h>


#ifdef CONFIG_SAY_HELLO
#include "say_hello.h"
#endif

// Settings
static const int32_t sleep_time_ms = 1000;

int main(void)
{
    uint32_t rnd;

#if defined(CONFIG_FPU) || defined(CONFIG_PICOLIBC_IO_FLOAT)    
    double rnd_float;
#endif

    // Do forever
    while (1)
    {
        // Print random number
        rnd = sys_rand32_get();
        
#if defined(CONFIG_FPU) || defined(CONFIG_PICOLIBC_IO_FLOAT)        
        rnd_float = (double)rnd / (__UINT32_MAX__ + 1.0);
        printk("Random value: %.3f\r\n", rnd_float);
#else   
        printk("Random value: %u\r\n", rnd);
#endif


#ifdef CONFIG_SAY_HELLO
        say_hello();
#endif

        // Sleep
        k_msleep(sleep_time_ms);
    }

    return 0;
}