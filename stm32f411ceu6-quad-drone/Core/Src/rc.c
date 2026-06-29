#include "rc.h"
#include "state.h"
#include <stdio.h>

static int16_t clamp(int16_t v, int16_t min, int16_t max)
{
    if (v < min) return min;
    if (v > max) return max;
    return v;
}

static rc_command_t parse_cmd(int v)
{
    switch (v)
    {
        case 1: return RC_CMD_CONTROL;
        case 2: return RC_CMD_ARM;
        case 3: return RC_CMD_DISARM;
        case 4: return RC_CMD_CALIBRATE;
        default: return RC_CMD_NONE;
    }
}

void rc_init(void)
{
    // future: timeout, failsafe
}

uint8_t rc_parse_message(const char *msg, rc_input_t *out)
{
    int lx, ly, rx, ry, cmd;

    int count = sscanf(msg, "%d,%d,%d,%d,%d",
                       &lx, &ly, &rx, &ry, &cmd);
//    printf(" MSG : %s\r\n", msg);
    if (count != 5)
    {
        out->valid = 0;
        return 0;
    }

    out->lx = clamp(lx, RC_MIN, RC_MAX);
    out->ly = clamp(ly, RC_MIN, RC_MAX);
    out->rx = clamp(rx, RC_MIN, RC_MAX);
    out->ry = clamp(ry, RC_MIN, RC_MAX);
    out->cmd = parse_cmd(cmd);
    get_state()->last_command = cmd;
    out->valid = 1;

    return 1;
}
