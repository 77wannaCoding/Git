#ifndef TOOL_H
#define TOOL_H

#include "global.h"
#include <stdio.h>

void clear_input_buffer();
char* timeToString(time_t timeVal, char* buf);
time_t stringToTime(const char* timeStr);

#endif