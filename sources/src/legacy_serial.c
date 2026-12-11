#define LEGACY_HEADER_SIZE 4U
#define LEGACY_CHECKSUM_SIZE 1U
#define LEGACY_MIN_FRAME_SIZE 5U


#include <legacy.h>
#include <stdio.h>

uint8_t legacy_compute_checksum(const uint8_t *data, uint8_t len)
{
    uint8_t checksum = 0U;

    for (uint8_t i = 0U; i < len; i++)
    {
        checksum ^= data[i];
    }

    return checksum;
}

static bool legacy_build_frame(
    uint8_t *frame,
    uint8_t capacity,
    uint8_t *frame_len,
    uint8_t seq_id,
    uint8_t cmd_id,
    const uint8_t *payload,
    uint8_t len
)
{
    /* Vérification des pointeurs */
    if ((frame == NULL) || (frame_len == NULL))
    {
        return false;
    }

    /* Vérification de la capacité minimale */
    if (capacity < LEGACY_MIN_FRAME_SIZE)
    {
        return false;
    }

    /* Vérification du payload */
    if ((len > 0U) && (payload == NULL))
    {
        return false;
    }

    /* Vérification de la capacité disponible */
    if (len > (capacity - LEGACY_MIN_FRAME_SIZE))
    {
        return false;
    }

    uint8_t index = 0U;

    frame[index++] = LEGACY_SOF;
    frame[index++] = seq_id;
    frame[index++] = cmd_id;
    frame[index++] = len;

    for (uint8_t i = 0U; i < len; i++)
    {
        frame[index++] = payload[i];
    }

    frame[index] = legacy_compute_checksum(frame, index);

    *frame_len = index + 1U;

    return true;
}

int main(void)
{
    uint8_t frame[16];
    uint8_t frame_len = 0U;

    uint8_t payload[] = {0x11, 0x22};

    bool result = legacy_build_frame(
        frame,
        sizeof(frame),
        &frame_len,
        0x03,
        0x55,
        payload,
        2U
    );

    if (result)
    {
        printf("Trame : ");

        for (uint8_t i = 0U; i < frame_len; i++)
        {
            printf("%02X ", frame[i]);
        }

        printf("\nTaille : %u\n", frame_len);
    }
    else
    {
        printf("Erreur de construction\n");
    }

    return 0;
}