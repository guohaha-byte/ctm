#include "account.h"
#include <string.h>
#include <stdio.h>
 extern ATM g_atm;
 void generate_card_number(char* card_num){
 	strcpy(card_num,INITAIL_CARD_PREFIX);
 	sprintf(card_num+strlen(INITAIL_CARD_PREFIX),"%08d",g_atm.account_count+1);
 	
 	
 }
