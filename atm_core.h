#ifndef ATM_CORE_H
#define ATM_CORE_H

#include "atm_config.h"
#include "atm_macros.h"
#include "atm_structs.h"
#include "atm_utils.h"

void init_atm();
Account* find_account_by_card(const char* card_num);
int verify_pin(const char* input_pin,const char* stored_pin);

#endif
