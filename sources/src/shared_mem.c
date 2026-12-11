/* CE FICHIER EST AUTOMATIQUEMENT GENERE */
/* NE PAS LE MODIFIER A LA MAIN */


#include "shared_mem.h"
#include "logger.h"

typedef struct {
    uint16_t dropped_logs;
    uint32_t bounds_error_count;
} shared_memory_t;

static shared_memory_t s_shm;

void shm_init(void) {
    s_shm.dropped_logs = (uint16_t)0U;
    s_shm.bounds_error_count = (uint32_t)0U;
}

uint16_t shm_get_dropped_logs(void) {
    return s_shm.dropped_logs;
}

bool shm_set_dropped_logs(uint16_t val) {
    if (val > (uint16_t)20U) {
        s_shm.bounds_error_count++;
        logger_push(LOG_LVL_ERROR, LOG_SRC_SYSTEM, 0xEEU, (uint16_t)val);
        return false;
    }
    s_shm.dropped_logs = val;
    return true;
}

uint32_t shm_get_bounds_error_count(void) {
    return s_shm.bounds_error_count;
}

bool shm_set_bounds_error_count(uint32_t val) {
    if (val > (uint32_t)4294967295U) {
        s_shm.bounds_error_count++;
        logger_push(LOG_LVL_ERROR, LOG_SRC_SYSTEM, 0xEEU, (uint16_t)val);
        return false;
    }
    s_shm.bounds_error_count = val;
    return true;
}


