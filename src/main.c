#include <assert.h>
#include <pico/error.h>
#include <pico/stdio.h>
#include <pico/time.h>
#include <pico/stdlib.h>
#include <pico/stdio_usb.h>
#include <pico/types.h>
#include <pico/assert.h>
#include <stdio.h>

#ifdef CYW43_WL_GPIO_LED_PIN
#include <pico/cyw43_arch.h>
#endif

#include "onewire.h"
#include "ds18b20.h"

#define ONEWIRE_GPIO        22
#define ONEWIRE_MAXDEVS     1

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
    sleep_ms(100);
    pico_led_set(0);
    sleep_ms(100);
}

const onewire_t onewire_protocol_init(uint gpio) {
    puts("[LOG] initializing onewire library...");
    
    onewire_t bus = nullptr;
    for(int pio_num = 0; pio_num < NUM_PIOS; pio_num += 1) {
        bus = onewire_init(pio_num, gpio);
        if (bus != nullptr) {
            break;
        }
    }
    return bus;
}

void blink_error(void) {
    pico_led_set(1);
    sleep_ms(100);
    pico_led_set(0);
    sleep_ms(100);
    pico_led_set(1);
    sleep_ms(50);
    pico_led_set(0);
    sleep_ms(50);
}

int main(void) {
    bool err = PICO_OK;
    err = stdio_init_all();
    sleep_ms(3000);
    //if (err == PICO_OK) {
    //    puts("[LOG] Stdio initialized.");
    //    puts("[LOG] Initializing LED...");
    //}
    //else {
    //    err = pico_led_init();
    //    for (uint32_t i = 0; i < 64 && err == PICO_OK; i++) {
    //        blink_error();
    //    }
    //    return 1;
    //}
    bool errTwo = pico_led_init();
    if (err == PICO_OK && errTwo != PICO_OK) {
        puts("[LOG] Failed to initialize LED, aborting...");
    }
    

    const onewire_t onewire_bus = onewire_protocol_init(ONEWIRE_GPIO);

    if (onewire_bus == nullptr) {
        printf("[ERROR] Failed to initialize onewire library");
        blink_error();
    }

    onewire_id_t id_list[ONEWIRE_MAXDEVS] = {0};

    int device_count = onewire_bus_scan(onewire_bus, id_list, sizeof(id_list)/sizeof(id_list[0]), OW_SEARCH_ROM);

    assert(device_count > 0);

    printf("Onewire device count: %i\n", device_count);
    for (int i = 0; i < device_count; i++) {
        printf("\t% 2d: family 0x%02x serial 0x%012llx crc 0x%02x ", 0, id_list[0].family, id_list[0].serial, id_list[i].crc);
        puts(onewire_check_crc(&id_list[i]) ? "(pass)": "(fail)");
    }


    uint32_t i = 0;

    float temp = 0;
    while (true) {
        blink();

        ds18b20_start_convert_all(onewire_bus);
        while (ds18b20_is_busy(onewire_bus)) {
            sleep_ms(10);
        }
        
        temp = ds18b20_fetch_temperature(onewire_bus, id_list);
        printf("Temperature: %f C\n", temp);




        //printf("Testy besty: %u\n", i);
        i++;
    }
    return 0;
}
