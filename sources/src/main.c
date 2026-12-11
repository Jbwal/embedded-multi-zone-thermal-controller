#include "../include/bsp.h"
#include "../include/hardware_map.h"
#include "../include/shared_mem.h"

#include <stdint.h>
#include <stdbool.h>

int main(void){

    bsp_init();
    bsp_debug_puts("Hello World!\n");

    

    return 0;
}