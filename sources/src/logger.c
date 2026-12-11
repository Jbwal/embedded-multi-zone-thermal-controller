#include <stdint.h>
#include <stdbool.h>
#include "../include/logger.h"
#include "../include/bsp.h"

static RingBuffer rb;

/* Initialisation du ring buffer de log */
void logger_init(void){
    rb.head = 0U;
    rb.tail = 0U;
    rb.count = 0U;
}

/* Ajoute un element au buffer, une fois que le buffer est plein, on écrase la première valeur*/
void logger_push(log_level_t level, log_source_t src, uint8_t code, uint16_t value){
    
    /* Ajouter la donnée au tableau */
    rb.log_entries[rb.head].level = level;
    rb.log_entries[rb.head].source = src;
    rb.log_entries[rb.head].event_code = code;
    rb.log_entries[rb.head].event_value = value;
    
    /* On check si le buffer est plein, on fait avancer la tail*/
    if(rb.count == LOG_QUEUE_CAPACITY){
        rb.tail = (rb.tail + 1) % LOG_QUEUE_CAPACITY; 
    }
    else{
        rb.count++;
    }

    /* Dans tous les cas, head avance de 1, et reviendra à la position 0 en cas de dépassement */
    rb.head = (rb.head + 1) % LOG_QUEUE_CAPACITY;
}



/* Je voulais afficher une case du ring buffer, donc un log, mais le bsp_puts ne peut 
   afficher qu'une suite de caractères ascii terminée par \0, on doit donc sérialiser les 
   cases de log_entries.
   La fonction append_u32 permet cela, et display_head affiche le tout dernier élément du buffer
*/
static char *append_u32(char *dst, uint32_t v)
{
    char tmp[10]; //buffer temporaire de 10
    uint8_t i = 0U; //index du tableau

    do {
        tmp[i++] = (char)('0' + (v % 10U));
        v /= 10U;
    } while (v != 0U);

    while (i > 0U) {
        *dst++ = tmp[--i];
    }
    return dst;
}

void display_count(void)
{
    char buf[12];
    char *p = append_u32(buf, rb.count);

    *p++ = '\n';
    *p = '\0';
    bsp_debug_puts(buf);
}

void display_head(void)
{
    static char buf[48];  
    char *p = buf;

    /* head pointe sur la prochaine case libre, le dernier log écrit est head - 1 */
    const log_entry_t *e = &rb.log_entries[(rb.head + LOG_QUEUE_CAPACITY - 1U) % LOG_QUEUE_CAPACITY];

    *p++ = '[';
    p = append_u32(p, e->timestamp_ms);
    *p++ = ' ';
    *p++ = (char)('0' + e->level);     /* 0..3 : un seul caractère suffit */
    *p++ = ' ';
    *p++ = (char)('0' + e->source);
    *p++ = ' ';
    p = append_u32(p, e->event_code);
    *p++ = ' ';
    p = append_u32(p, e->event_value);
    *p++ = '\n';
    *p = '\0';

    bsp_debug_puts(buf);
}