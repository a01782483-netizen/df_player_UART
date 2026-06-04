#pragma once

#include <driver/gpio.h>
#include <driver/uart.h>
#include <esp_rom_sys.h>

class Df_player {
    public:
    Df_player(uart_port_t uart, gpio_num_t tx, gpio_num_t rx);
    void play();
    void pause();
    void next();
    void set_volume(int vol); // 0-30

    private:
    uart_port_t _uart;
    void send_cmd(uint8_t cmd, uint16_t param);
};