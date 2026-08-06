#include "file_io.h"
#include "atm_config.h"
#include <stdio.h>
extern ATM g_atm;

void save_accounts(){
	FILE* fp;
	int i;
	fp=fopen(ACCOUNT_FILE,"w");
	if(fp==NULL){
		printf("错误：无法保存账户数据！\n");
		return;
	}
	fprintf(fp,"%d\n",g_atm.account_count);
	for(i=0;i<g_atm.account_count;i++){
		fprintf(fp,"%s %s %s %f %d\n",g_atm.accounts[i].card_num,
		                                g_atm.accounts[i].pin,
										g_atm.accounts[i].name,
										g_atm.accounts[i].balance,
										g_atm.accounts[i].status);									
	}
	fclose(fp);
	LOG("保存账户数据成功！\n");
	
}
void load_accounts(){
	FILE* fp;
	int i;
	fp=fopen(ACCOUNT_FILE,"r");
	if(fp==NULL){
		LOG("账户文件不存在！\n");
		return;
	}
	fscanf(fp,"%d",&g_atm.account_count);
    for(i=0;i<g_atm.account_count;i++){
	fscanf(fp,"%s %s %s %f %d\n",g_atm.accounts[i].card_num,
	                               g_atm.accounts[i].pin,
								   g_atm.accounts[i].name,
								   &g_atm.accounts[i].balance,
								   &g_atm.accounts[i].status);
    }
    fclose(fp);
    LOG("账户数据加载成功！\n");
}
void save_records(){
	FILE* fp;
	int i;
	fp=fopen(RECORD_FILE,"w");
		if(fp==NULL){
			printf("无法保存交易数据！\n");
			return;
		}
		fprintf(fp,"%d\n",g_atm.record_count);
		for(i=0;i<g_atm.record_count;i++){
			fprintf(fp,"%d %s %f %s\n",g_atm.records[i].type,
			                             g_atm.records[i].card_num,
										 g_atm.records[i].amount,
										 g_atm.records[i].time);
										 
		}
		fclose(fp);
		LOG("交易记录保存成功！\n");
}
void load_records(){
	FILE* fp;
	int i;
	fp=fopen(RECORD_FILE,"r");
	if(fp==NULL){
		LOG("交易记录文件不存在！\n");
		return;
	}
	fscanf(fp,"%d",&g_atm.record_count);
    for(i=0;i<g_atm.record_count;i++){
	fscanf(fp,"%d %s %f %[^\n]",&g_atm.records[i].type,
	                               g_atm.records[i].card_num,
								   &g_atm.records[i].amount,
								   g_atm.records[i].time);
    }
    fclose(fp);
    LOG("加载交易数据成功！\n");
}
