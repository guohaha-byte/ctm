#ifndef TRANSACTION_H
#define TRANSACTION_H

#include "atm_config.h"
#include "atm_structs.h"
#include "atm_core.h"
#include "atm_ops.h"

#define TRANS_DEPOSIT 1
#define TRANS_WITHDRAW 2
#define TRANS_TRANSFER 3
#define TRANS_TRANSFER_IN 4

typedef int(*TransactionCallback)(float amount);
int deposit(float amount);
int withdraw(float amount);
int transfer(const char*target_card,float amount);
void add_transaction_record(int type,const char* card_num,float amount);
void view_transaction_history();

#endif
