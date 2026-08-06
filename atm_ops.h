#ifndef ATM_OPS_H
#define ATM_OPS_H

#include "atm_config.h"
#include "atm_structs.h"
#include "atm_core.h"
#include "account.h"

int create_account(const char* name,const char* pin);
int login(const char* card_num,const char* pin);
void logout();
float check_balance();
int change_pin(const char*old_pin,const char* new_pin);

#endif
