#ifndef LEGACY_H
#define LEGACY_H

#include <stdint.h>
#include <stdbool.h>

#define LEGACY_SERIAL_TIMEOUT_MS 80U
#define LEGACY_SERIAL_MAX_RETRIES 3U
#define LEGACY_SOF      0xAAU
#define LEGACY_ACK_SOF  0xFAU
#define CMD_RESET_ALARM 0x55U

typedef enum {
    LEGACY_STATUS_IDLE = 0,
    LEGACY_STATUS_BUSY_WAITING,
    LEGACY_STATUS_DELIVERED,
    LEGACY_STATUS_ERROR_TIMEOUT
} legacy_serial_status_t;

typedef void (*legacy_serial_command_callback)(uint8_t cmd_id, const uint8_t *payload, uint8_t len);

void legacy_serial_init(legacy_serial_command_callback on_cmd_received);
bool legacy_serial_send_async(uint8_t cmd_id, const uint8_t *payload, uint8_t len);

/* lit un message sur la ligne UART0 sns attendre*/
void legacy_serial_poll(void);  

/* retourne le statut de la ligne legacy */
legacy_serial_status_t legacy_serial_get_status(void);

// Checksum computing
uint8_t legacy_compute_checksum(const uint8_t *data, uint8_t len);

#endif