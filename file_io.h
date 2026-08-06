#ifndef FILE_IO_H
#define FILE_IO_H

#include "atm_config.h"
#include "atm_structs.h"
#include "atm_core.h"

#define ACCOUNT_FILE "account.dat"
#define RECORD_FILE "records.dat"

void save_accounts();
void load_accounts();
void save_records();
void load_records();

#endif
