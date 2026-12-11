#include "../include/bsp.h"
#include "../include/hardware_map.h"
#include "../include/logger.h"

#include <stdint.h>
#include <stdbool.h>

int main(void){

    //j'init le bsp, et je fais un affichage sur l'uart2
    bsp_init();
    bsp_debug_puts("Hello World!\n");

    //je prend le tick de départ après l'init
    //uint32_t last_tick_20ms  = bsp_get_tick_ms();

    logger_init();

    logger_push(1, 1, 113, 116);

    display_head();
    display_count();

    while(1){
        

        //allumer et éteindre et la led toutes les 2 secondes
        // if( (bsp_get_tick_ms() - last_tick_20ms) >= 2000U){

        //     //on met à jour le tick pour prendre le moment actuel
        //     last_tick_20ms  = bsp_get_tick_ms();

        //     //inverser l'état du registre de la led
        //     HW_MMIO->LEDS ^= (1U << 0);

        //     if( HW_MMIO->LEDS & (1U << 0)){
        //         bsp_debug_puts("la led est allumée");
        //     }
        //     else{
        //         bsp_debug_puts("la led est éteinte");
        //     }
        // }    

      
       
    }

    return 0;
}