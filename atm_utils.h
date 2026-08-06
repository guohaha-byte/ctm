#ifndef ATM_UTILS_H
#define ATM_UTILS_H

#include "atm_config.h"
#include <stdio.h>

static inline float calculate_interest(float balance){
    return (float)(balance * RATE);
}

static inline void clear_screen(){
    // 更高效的清屏方式，用换行填充
    int i;
    for(i=0; i<25; i++) printf("\n");
}

static inline void pause(){
    printf("\n按任意键继续...");
    // 清空缓冲区残留的所有字符，直到换行
    while(getchar() != '\n');
    getchar();
}

#endif
