#include "rc.h"

typedef struct {
   rc_command_t last_command;
   int8_t ready_flag;
   int8_t calibration_flag;
   int8_t arm_flag; 
} drone_state_t;

void init_state();
drone_state_t* get_state();
int8_t* get_state_ready();
void process_state();
void test_arm();
