#include "atm_core.h"
#include <string.h>

ATM g_atm;

void init_atm(){
	g_atm.account_count=0;
    g_atm.record_count=0;
    g_atm.current_user=NULL;
	}
Account* find_account_by_card(const char* card_num){

	for(int i=0;i<g_atm.account_count;i++){
		if(strcmp(g_atm.accounts[i].card_num,card_num)==0){
			return &g_atm.accounts[i];
		}
	}
	return NULL;
}

int verify_pin(const char* input_pin,const char* stored_pin){
	if(CHECK_PIN(input_pin) && strcmp(input_pin,stored_pin)==0){
		return 1;
	}
	return 0;
}
