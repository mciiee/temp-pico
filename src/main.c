#include <pico/stdio.h>
#include <pico/time.h>
#include <pico/stdlib.h>
#include <pico/stdio_usb.h>

#ifdef CYW43_WL_GPIO_LED_PIN
#include <pico/cyw43_arch.h>
#endif

int pico_led_init(void) {
    #ifdef PICO_DEFAULT_LED_PIN
        gpio_init(PICO_DEFAULT_LED_PIN);
        gpio_set_dir(PICO_DEFAULT_LED_PIN, GPIO_OUT);
        return PICO_OK;
    #elifdef CYW43_WL_GPIO_LED_PIN
        return cyw43_arch_init();
    #else
    #error "Unknown platform: unable to define a default led pin"
    #endif
}

void pico_led_set(bool state) {
    #ifdef PICO_DEFAULT_LED_PIN
        gpio_put(PICO_DEFAULT_LED_PIN, state);
    #elifdef CYW43_WL_GPIO_LED_PIN
        cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, state);
    #endif
}

void blink(void) {
    pico_led_set(1);
    sleep_ms(200);
    pico_led_set(0);
    sleep_ms(200);
}

int main(void) {
    pico_led_init();
    stdio_init_all();
    uint32_t i = 0;
    while (true) {
        blink();
        printf("Testy besty: %u\n", i);
        i++;
    }
    return 0;
}
