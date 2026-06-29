#ifndef RC_H
#define RC_H

#include <stdint.h>

#define RC_MIN   -50
#define RC_MAX    50

typedef enum {
    RC_CMD_NONE = 0,
    RC_CMD_CONTROL,
    RC_CMD_ARM,
    RC_CMD_DISARM,
    RC_CMD_CALIBRATE
} rc_command_t;

typedef struct {
    int16_t lx;
    int16_t ly;
    int16_t rx;
    int16_t ry;
    rc_command_t cmd;
    uint8_t valid;
} rc_input_t;

void rc_init(void);

/* парсить: "lx,ly,rx,ry,cmd" */
uint8_t rc_parse_message(const char *msg, rc_input_t *out);

#endif
