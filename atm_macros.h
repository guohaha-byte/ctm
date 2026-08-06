#ifndef ATM_MACROS_H
#define ATM_MACROS_H

#include "atm_config.h"
#include<string.h>

#define ABS(x) (x)>0?(x):(-x)
#define MAX(a,b) ((a)>(b)?(a):(b))
#define MIN(a,b) ((a)<(b)?(a):(b))
#define CHECK_PIN(pin) (strlen(pin)==PIN_LENGTH)
#define IS_POSITIVE(amount) ((amount)>0)
#define CHECK_WITHDRAW(balance,amount) ((balance)>=(amount)&&(amount)<=MAX_WITHDRAW)
#define FORMAT_BALANCE(balance) printf("%.2f",balance)
#endif
