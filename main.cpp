#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/uart.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "Df_player.h"

enum State { 
    STATE_1, 
    STATE_2,  
};


extern "C" void app_main(void){  
    
    State current_state = STATE_1, last_state = STATE_1;
    bool is_new_state = true;


    Df_player musiquita(UART_NUM_1, GPIO_NUM_25, GPIO_NUM_26);


    musiquita.set_volume(15);  // volumen medio
    musiquita.play();

    vTaskDelay(pdMS_TO_TICKS(5000));  // espera 5s

    musiquita.set_volume(25);  // sube volumen
    vTaskDelay(pdMS_TO_TICKS(5000));  // espera 5s

    musiquita.pause();  // pausa


    while(true){
        
        

        // switch (current_state){
        //     case STATE_1:
        //         if (is_new_state) {
        //             printf(">> [STATE 1] TURNING DOWN THE VOLUME...\n");
        //         }    
            
        //         musiquita.bajar_vol(500);
        //         current_state = STATE_2;

        //         break;
        
        //     case STATE_2:
        //         if (is_new_state) {
        //             printf(">> [STATE 2] tURNING UP THE VOLUME...\n");
        //         }

        //         musiquita.subir_vol(500);
        //         current_state = STATE_1;
        //         break;
        // }
        // if(current_state != last_state) {
        //     last_state = current_state;
        //     is_new_state = true;
        // } else {
        //     is_new_state = false;
        // }   


    }
}