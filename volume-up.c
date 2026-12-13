#include <stdio.h>
#include "pico/stdlib.h"
#include "pico/cyw43_arch.h"
#include "hardware/gpio.h"

#include "usb_part/usb_part.h"
#include "bsp.h"

// #define DEBOUNCE_DELAY_MS 



void initLedGpio(const uint32_t gpioN)
{
    gpio_init(gpioN);
    gpio_set_dir(gpioN, true);
    // gpio_set_input_enabled(gpioN, false);
    gpio_put(gpioN, 0);
}

int main()
{
    usbInit();
    stdio_init_all();

    // Initialise the Wi-Fi chip
    if (cyw43_arch_init()) {
        printf("Wi-Fi init failed\n");
        return -1;
    }

    // initLedGpio(VOL_UP_LED);
    // initLedGpio(VOL_DN_LED);
    initLedGpio(USB_STATUS_LED);    

    gpio_init(UART_TX);
    gpio_init(UART_RX);
    gpio_set_function(UART_TX, 2);
    gpio_set_function(UART_RX, 2);

    bspInit();

    printf("Yay!\n");
    while (true) {
        // static int count = 0;
        // printf("Hello, world! %d\n", count++);
        usbLoop();
        bspTask();
        // static int count = 0;
        // printf("Hello, world! %d\n", count++);
        // sleep_ms(1000);
    }
}
