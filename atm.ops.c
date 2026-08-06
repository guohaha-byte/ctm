#include "atm_ops.h"
#include <string.h>
#include <stdio.h>
 extern ATM g_atm;
 
 int create_account(const char* name,const char* pin){
 	Account* acc;
 	if(g_atm.account_count>= MAX_ACCOUNTS){
	 	printf("错误；系统账户已满！\n");
	 	return 0;
	 }
	 if(!CHECK_PIN(pin)){
	 	printf("错误：密码必须是6位数字！\n");
	 	return 0;
	 }
	 acc=&g_atm.accounts[g_atm.account_count];
	 generate_card_number(acc->card_num);
	 strcpy(acc->pin,pin);
	 strcpy(acc->name,name);
	 acc->balance=0.0;
	 acc->status=0;
	 g_atm.account_count++;
	 printf("\n开户成功!\n");
	 printf("卡号：%s\n",acc->card_num);
	 printf("姓名：%s\n",acc->name);
	 printf("初始余额：%.2f\n",acc->balance);
	 return 1;
 }
 int login(const char* card_num,const char* pin){
 	Account* acc=find_account_by_card(card_num);
 	if(acc==NULL){
	 	printf("错误：卡号不存在！\n");
	 	return 0;
	 }
	 if(acc->status!=0){
	 	printf("错误：账户已被冻结！\n");
	 	return 0;
	 }
	 if(!verify_pin(pin,acc->pin)){
	 	printf("错误：密码错误！\n");
	 	return 0;
	 }
	 g_atm.current_user=acc;
	 printf("\n登录成功！欢迎您,%s",acc->name);
	 return 1;
	 
 }
 void logout(){
 	g_atm.current_user=NULL;
 	printf("\n退出登录！\n");
 }
 float check_balance(){
 	if(g_atm.current_user==NULL){
	 	printf("错误：请先登录\n");
	 	return -1;
	 }
	 return g_atm.current_user->balance;
 }
 int change_pin(const char* old_pin,const char* new_pin){
 	if(g_atm.current_user==NULL){
	 	printf("错误：请先登录！\n");
	 	return -1;
	 }
	 if(!verify_pin(old_pin,g_atm.current_user->pin)){
	 	printf("错误：原密码错误！\n");
	 	return 0;
	 }
	 if(!CHECK_PIN(new_pin)){
	 	printf("错误：新密码必须是六位数字！\n");
	 	return 0;
	 }
	 strcpy(g_atm.current_user->pin,new_pin);
	 printf("修改密码成功！\n");
	 return 1;
 }
