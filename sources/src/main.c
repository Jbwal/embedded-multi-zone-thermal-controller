#include "../include/bsp.h"
#include "../include/hardware_map.h"
#include "../include/shared_mem.h"

#include <stdint.h>
#include <stdbool.h>

int main(void){

    //j'init le bsp, et je fais un affichage sur l'uart2
    bsp_init();
    bsp_debug_puts("Hello World!\n");

    //je prend le tick de départ après l'init
    //uint32_t last_tick_20ms  = bsp_get_tick_ms();

    shm_init();

    return 0;
}