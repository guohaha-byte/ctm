#include "transaction.h"
#include <string.h>
#include <stdio.h>
#include <time.h>

extern ATM g_atm;
static int validate_deposit(float amount){
if(g_atm.current_user==NULL) return 0;
return IS_POSITIVE(amount);	
}
static int validate_withdraw(float amount){
	if(g_atm.current_user==NULL) return 0;
	if(!IS_POSITIVE(amount)) return 0;
	return CHECK_WITHDRAW(g_atm.current_user->balance,amount);
}
static int validate_transfer(float amount){
		if(g_atm.current_user==NULL) return 0;
		if(!IS_POSITIVE(amount)) return 0;
		return CHECK_WITHDRAW(g_atm.current_user->balance,amount);
}
static int execute_transaction(TransactionCallback validate,float amount,const char* operation,int trans_type,const char* target_card){
    Account* target;
    if(g_atm.current_user==NULL){
        printf("错误：请先登录！\n");
        return 0;
    }
    if(!validate(amount)){
        printf("错误：%s验证失败\n",operation);
        return 0;
    }
    if(trans_type==TRANS_DEPOSIT){
        g_atm.current_user->balance+=amount;
    }else if(trans_type==TRANS_WITHDRAW){
        g_atm.current_user->balance-=amount;
    }else if(trans_type==TRANS_TRANSFER){
        g_atm.current_user->balance-=amount;
        target=find_account_by_card(target_card);
        target->balance+=amount;
    }
    // ? 关键：统一添加交易记录
    add_transaction_record(trans_type, g_atm.current_user->card_num, amount);
    printf("%s成功！金额：%.2f\n",operation,amount);
    return 1;
}
void add_transaction_record(int type, const char* card_num,float amount){
	TransactionRecord* record;
	time_t now;
	if(g_atm.record_count>=MAX_RECORDS){
		printf("错误：交易记录已满！\n");
		return;
	}
	record=&g_atm.records[g_atm.record_count];
	record->type=type;
	strcpy(record->card_num,card_num);
	record->amount=amount;
	now=time(NULL);
	strftime(record->time,sizeof(record->time),"%Y-%m-%d %H:%M:%S",localtime(&now));
	g_atm.record_count++;
}

int deposit(float amount){
	return execute_transaction(validate_deposit,amount,"存款",TRANS_DEPOSIT,NULL);
	
}
int withdraw(float amount){
	return execute_transaction(validate_withdraw,amount,"取款",TRANS_WITHDRAW,NULL);
}
int transfer(const char* target_card,float amount){
    Account* target;
    int result;
    target=find_account_by_card(target_card);
    if(target==NULL){
        printf("目标账户不存在！\n");
        return 0;
    }
    if(strcmp(g_atm.current_user->card_num,target_card)==0){
        printf("不能给自己转账！\n");
        return 0;
    }
    result=execute_transaction(validate_transfer,amount,"转账",TRANS_TRANSFER,target_card);
    if(result){
        printf("转账成功,目标卡号：%s\n",target_card);
        add_transaction_record(TRANS_TRANSFER_IN, target_card, amount);
    }
    return result;
}
void view_transaction_history(){
	int i;
	TransactionRecord* record;
	const char* type_name;
	if(g_atm.current_user==NULL){
		printf("错误：请先登录！\n");
		return;
	}
	printf("\n交易记录:\n");
	printf("==================================================\n");
	printf("类型\t\t金额\t\t时间\n");
	printf("==================================================\n");
	for(i=g_atm.record_count-1;i>=0;i--){
		record=&g_atm.records[i];
		if(strcmp(record->card_num,g_atm.current_user->card_num)==0){
			switch (record->type) {
				case TRANS_DEPOSIT:
					type_name="存款";
					break;
				case TRANS_WITHDRAW:
					type_name="取款";
					break;
				case TRANS_TRANSFER:
					type_name="转出";
					break;
				case TRANS_TRANSFER_IN:
					type_name="转入";
					break;
				default:
					type_name="未知";
			}
			printf("%s\t\t%.2f\t\t%s\n",type_name,record->amount,record->time);
		}
	}
	printf("=================================================");
}
