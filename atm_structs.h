#ifndef ATM_STRUCTS_H
#define ATM_STRUCTS_H

#include "atm_config.h"
typedef struct{
	char card_num[20];
	char pin[7];
	char name[20];
	float balance;
	int status;
}Account;

typedef struct{
	int type;
	char card_num[20];
	float amount;
	char time[20];
}TransactionRecord;

typedef struct{
	Account accounts[MAX_ACCOUNTS];
	TransactionRecord records[MAX_RECORDS];
	int account_count;
	int record_count;
	Account*current_user;
}ATM;

extern ATM g_atm;
#endif
