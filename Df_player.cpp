#include "Df_player.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

Df_player::Df_player(uart_port_t uart, gpio_num_t tx, gpio_num_t rx){
    _uart = uart;

    uart_config_t config = {
        .baud_rate = 9600,
        .data_bits = UART_DATA_8_BITS,
        .parity = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
    };
    uart_driver_install(uart, 256, 0, 0, NULL, 0);
    uart_param_config(uart, &config);
    uart_set_pin(uart, tx, rx, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE);

    esp_rom_delay_us(2000000); // 2s para que inicie el DFPlayer
}

void Df_player::send_cmd(uint8_t cmd, uint16_t param){
    uint8_t buf[10];
    buf[0] = 0x7E; // start
    buf[1] = 0xFF; // version
    buf[2] = 0x06; // length
    buf[3] = cmd;
    buf[4] = 0x00; // no feedback
    buf[5] = (param >> 8) & 0xFF;
    buf[6] = param & 0xFF;
    buf[7] = 0xEF; // end

    uart_write_bytes(_uart, (const char*)buf, 8);
}

void Df_player::play(){
    send_cmd(0x0D, 0); // play
}

void Df_player::pause(){
    send_cmd(0x0E, 0); // pause
}

void Df_player::next(){
    send_cmd(0x01, 0); // next song
}

void Df_player::set_volume(int vol){
    send_cmd(0x06, vol); // 0-30
}