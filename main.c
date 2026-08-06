#include "atm_core.h"
#include "atm_ops.h"
#include "transaction.h"
#include "atm_utils.h"
#include "file_io.h"
#include <stdio.h>
#include <string.h>
#include <conio.h>  

extern ATM g_atm;



// 未登录状态主菜单
void show_main_menu(){
    printf("\n");
    printf("================================================\n");
    printf("        %s ATM系统\n", BANK_NAME);
    printf("================================================\n");
    printf("          1. 开户\n");
    printf("          2. 登录\n");
    printf("          0. 退出系统\n");
    printf("================================================\n");
    printf("请输入你的选择：");
}

// 登录后主菜单
void show_login_menu(){
    printf("\n");
    printf("================================================\n");
    printf("        %s ATM系统\n", BANK_NAME);
    printf("================================================\n");
    printf("          1. 查询余额\n");
    printf("          2. 存款\n");
    printf("          3. 取款\n");
    printf("          4. 转账\n");
    printf("          5. 修改密码\n");
    printf("          6. 交易记录\n");
    printf("          0. 退出登录\n");
    printf("================================================\n");
    printf("请输入您的选择：");
}

int main(){
    int choice;
    char name[20], pin[7], new_pin[7];
    char card_num[20], target_card[20];
    float amount;
    int login_result;  // 新增：接收登录结果

    // 初始化
    init_atm();
    load_accounts();
    load_records();
    printf("欢迎使用%s ATM系统！\n", BANK_NAME);

    while(1){
        if(g_atm.current_user == NULL){
            show_main_menu();
        }else{
            show_login_menu();
        }
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                if(g_atm.current_user == NULL){
                    printf("\n请输入姓名：");
                    scanf("%19s", name);  // 加长度限制
                    printf("\n请输入6位数密码：");
                    scanf("%6s", pin);    // 补充读取密码
                    create_account(name, pin);
                }else{
                    amount = check_balance();
                    printf("\n当前余额: %.2f\n", amount);
                }
                break;

            case 2:
                if(g_atm.current_user == NULL){
                    printf("\n请输入卡号：");
                    scanf("%19s", card_num);
                    printf("\n请输入6位数密码：");
                    scanf("%6s", pin);
                    login_result = login(card_num, pin);
                    if(login_result == 0){
                        printf("登录失败，请检查卡号和密码！\n");
                    }else{
                        printf("登录成功！\n");
                    }
                }else{
                    printf("请输入存款金额：\n");
                    scanf("%f", &amount);
                    deposit(amount);
                }
                break;

            case 3:
                if(g_atm.current_user == NULL){
                    printf("错误：请先登录！\n");
                    break;
                }
                printf("\n请输入取款金额：");
                scanf("%f", &amount);
                withdraw(amount);
                break;

            case 4:
                if(g_atm.current_user == NULL){
                    printf("错误：请先登录！\n");
                    break;
                }
                printf("\n请输入对方卡号：");
                scanf("%19s", target_card);
                printf("\n请输入转账金额：");
                scanf("%f", &amount);
                transfer(target_card, amount);
                break;

            case 5:
                if(g_atm.current_user == NULL){
                    printf("错误：请先登录！\n");
                    break;
                }
                printf("\n请输入原密码：");
                scanf("%6s", pin);
                printf("\n请输入新密码：");
                scanf("%6s", new_pin);
                change_pin(pin, new_pin);
                break;

            case 6:
                if(g_atm.current_user == NULL){
                    printf("错误：请先登录！\n");
                    break;
                }
                view_transaction_history();
                break;

            case 0:
                if(g_atm.current_user == NULL){
                    save_accounts();
                    save_records();
                    printf("\n感谢使用%s ATM系统!\n", BANK_NAME);
                    return 0;
                }else{
                    logout();
                    printf("已退出登录！\n");
                }
                break;

            default:
                printf("无效选择，请重新输入！\n");
                break;
        }

        // 暂停并清屏
        // 暂停并清屏
		printf("\n按任意键继续...");
		while(getchar() != '\n');  // 清空缓冲区
		pause();                 // 等待按键
		clear_screen();
    }

    return 0;
}
