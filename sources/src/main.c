#include "../include/bsp.h"
#include "../include/hardware_map.h"
#include "../include/shared_mem.h"
#include "../include/logger.h"

#include <stdint.h>
#include <stdbool.h>

int main(void){

    bsp_init();
    bsp_debug_puts("Hello World!\n");

    /* J'envoie x valeurs pour tester le fonctionnement du logger */
    logger_init();
    logger_push(LOG_LVL_INFO, LOG_SRC_SYSTEM, 0x01U, 0x1234U);
    logger_push(LOG_LVL_WARNING, LOG_SRC_LEGACY_SERIAL, 0x02U, 0x5678U);
    logger_push(LOG_LVL_ERROR, LOG_SRC_MODBUS_UDP, 0x03U, 0x9ABCU);
    logger_push(LOG_LVL_CRITICAL, LOG_SRC_ALGO_FSM, 0x04U, 0xDEF0U);
    logger_push(LOG_LVL_INFO, LOG_SRC_SYSTEM, 0x05U, 0x1111U);
    logger_push(LOG_LVL_WARNING, LOG_SRC_LEGACY_SERIAL, 0x06U, 0x2222U);
    logger_push(LOG_LVL_ERROR, LOG_SRC_MODBUS_UDP, 0x07U, 0x3333U);
    logger_push(LOG_LVL_CRITICAL, LOG_SRC_ALGO_FSM, 0x08U, 0x4444U);
    logger_push(LOG_LVL_INFO, LOG_SRC_SYSTEM, 0x09U, 0x5555U);
    logger_push(LOG_LVL_WARNING, LOG_SRC_LEGACY_SERIAL, 0x0AU, 0x6666U);
    logger_push(LOG_LVL_ERROR, LOG_SRC_MODBUS_UDP, 0x0BU, 0x7777U);
    logger_push(LOG_LVL_CRITICAL, LOG_SRC_ALGO_FSM, 0x0CU, 0x8888U);
    logger_push(LOG_LVL_INFO, LOG_SRC_SYSTEM, 0x0DU, 0x9999U);
    logger_push(LOG_LVL_WARNING, LOG_SRC_LEGACY_SERIAL, 0x0EU, 0xAAAAU);
    logger_push(LOG_LVL_ERROR, LOG_SRC_MODBUS_UDP, 0x0FU, 0xBBBBU);
    logger_push(LOG_LVL_CRITICAL, LOG_SRC_ALGO_FSM, 0x10U, 0xCCCCU);
    logger_push(LOG_LVL_INFO, LOG_SRC_SYSTEM, 0x11U, 0xDDDDU);
    logger_push(LOG_LVL_WARNING, LOG_SRC_LEGACY_SERIAL, 0x12U, 0xEEEEU);
    logger_push(LOG_LVL_ERROR, LOG_SRC_MODBUS_UDP, 0x13U, 0xFFFFU);
    logger_push(LOG_LVL_CRITICAL, LOG_SRC_ALGO_FSM, 0x14U, 0x1000U);

    /* J'affiche le nombre de logs dans le buffer */
    /* Le display count devrait donc retourner 16, car le buffer est plein */
    display_count();

    /* J'affiche le dernier log ajouté */
    display_head();

    /* J'affiche le nombre de logs supprimés */
    display_dropped_logs();

    return 0;
}