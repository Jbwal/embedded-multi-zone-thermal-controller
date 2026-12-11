/* CE FICHIER EST AUTOMATIQUEMENT */
/* NE PAS LE MODIFIER A LA MAIN */


#ifndef SHARED_MEM_H_
#define SHARED_MEM_H_

#include <stdint.h>
#include <stdbool.h>

void shm_init(void);

uint16_t shm_get_dropped_logs(void);
bool shm_set_dropped_logs(uint16_t val);
uint32_t shm_get_bounds_error_count(void);
bool shm_set_bounds_error_count(uint32_t val);

#endif
