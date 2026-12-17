#ifndef __TOOLKIT_H
#define __TOOLKIT_H

#include "toolkit_effect.h"

//enum {
//    TOOL_CHANNEL_ERROR = 0,
//    TOOL_CHANNEL_MIC,
//    TOOL_CHANNEL_MUSIC,
//};

void toolkit_init(void);
void toolkit_exit(void);
void toolkit_process(void);
void effect_tool_ack_err(void);

#endif // __TOOLKIT_H
