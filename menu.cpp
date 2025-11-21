#include "menu.h"
#include "user_service.h"
#include "tool.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define COLOR_RESET   "\x1B[0m"
#define COLOR_RED    "\x1B[31m"
#define COLOR_GREEN   "\x1B[32m"
#define COLOR_YELLOW  "\x1B[33m"

void mainMenu() {
    system("cls");
    printf(COLOR_RED "====================================================\n");
    printf("                银行账户管理系统\n");
    printf("====================================================\n" COLOR_RESET);
    printf("            *       1. 用户功能            *       \n");
    printf("            *       2. 管理员功能          *       \n");
    printf("            *       0. 退出系统            *       \n");
    printf(COLOR_RED "====================================================\n" COLOR_RESET);
    printf("请选择：");
}

void users() {
    system("cls");
    printf(COLOR_GREEN "====================================================\n");
    printf("                  用户功能菜单\n");
    printf("====================================================\n" COLOR_RESET);
    printf("            *       1. 注册            *       \n");
    printf("            *       2. 登录            *       \n");
    printf("            *       0. 返回            *       \n");
    printf(COLOR_GREEN "====================================================\n" COLOR_RESET);
    printf("请选择：");

    int choice;
    scanf_s("%d", &choice);
    clear_input_buffer();

    lpUserNode curr = NULL;

    switch (choice) {
    case 1:
        printf("----------------------------------*用户注册*----------------------------------\n");
        registerUser();
        system("pause");
        users();
        break;
    case 2:
        printf("----------------------------------*用户登录*----------------------------------\n");
        curr = loginUser();
        if (curr == NULL) {
            printf("登录失败，请重试。\n");
            system("pause");
            system("cls");
            users();
            return;
        }
        userMenu(curr);
        break;
    case 0:
        return;
    default:
        printf("无效选择！\n");
        system("pause");
        users();
        break;
    }
}

void userMenu(lpUserNode user) {
    if (!user) return;

    int choice;
    do {
        system("cls");
        printf(COLOR_GREEN "====================================================\n");
        printf("                  用户操作菜单\n");
        printf("====================================================\n" COLOR_RESET);
        printf("欢迎您，%s（账户：%s）\n", user->data.username, user->data.accountId);
        printf("当前余额：%.2f\n", user->data.balance);
        printf(COLOR_GREEN "====================================================\n" COLOR_RESET);
        printf("            *       1. 存款                *       \n");
        printf("            *       2. 取款                *       \n");
        printf("            *       3. 转账                *       \n");
        printf("            *       4. 查询交易记录        *       \n");
        printf("            *       5. 修改密码            *       \n");
        printf("            *       0. 退出登录            *       \n");
        printf(COLOR_GREEN "====================================================\n" COLOR_RESET);
        printf("请选择：");

        scanf_s("%d", &choice);
        clear_input_buffer();

        double amount;
        char targetAccount[MAX_ID];
        char newPwd[MAX_PWD];

        switch (choice) {
        case 1:
            printf("----------------------------------*存款操作*----------------------------------\n");
            printf("请输入存款金额：");
            scanf_s("%lf", &amount);
            if (deposit(user, amount)) {
                printf("存款成功！\n");
            }
            else {
                printf("存款失败！\n");
            }
            system("pause");
            break;
        case 2:
            printf("----------------------------------*取款操作*----------------------------------\n");
            printf("请输入取款金额：");
            scanf_s("%lf", &amount);
            if (withdraw(user, amount)) {
                printf("取款成功！\n");
            }
            else {
                printf("取款失败！余额不足或金额无效。\n");
            }
            system("pause");
            break;
        case 3:
            printf("----------------------------------*转账操作*----------------------------------\n");
            printf("请输入目标账户：");
            scanf_s("%s", targetAccount, (unsigned)_countof(targetAccount));
            printf("请输入转账金额：");
            scanf_s("%lf", &amount);
            if (transfer(user, targetAccount, amount)) {
                printf("转账成功！\n");
            }
            else {
                printf("转账失败！余额不足或金额无效。\n");
            }
            system("pause");
            break;
        case 4: {
            printf("--------------------------------*交易记录查询*--------------------------------\n");
            lpTransactionNode transList = getTransactionsByAccount(user->data.accountId);
            printTransactionTable(transList, user->data.accountId);
            freeTransactionList(&transList);
            system("pause");
            break;
        }
        case 5:
            printf("----------------------------------*密码修改*----------------------------------\n");
            printf("请输入新密码：");
            scanf_s("%s", newPwd, (unsigned)_countof(newPwd));
            strcpy_s(user->data.password, MAX_PWD, newPwd);
            if (updateUser(user)) {
                printf("密码修改成功！\n");
            }
            else {
                printf("密码修改失败！\n");
            }
            system("pause");
            break;
        case 0:
            return;
        default:
            printf("无效选择！\n");
            system("pause");
            break;
        }
    } while (choice != 0);
}



void adminMenu() {
    char inputId[MAX_ID], inputPwd[MAX_PWD];
    int isAdmin = 0;

    system("cls");
    printf(COLOR_YELLOW "====================================================\n");
    printf("                管理员登录界面\n");
    printf("====================================================\n" COLOR_RESET);
    printf("请输入管理员账号：");
    scanf_s("%s", inputId, (unsigned)_countof(inputId));
    printf("请输入管理员密码：");
    scanf_s("%s", inputPwd, (unsigned)_countof(inputPwd));

    for (int i = 0; i < ADMIN_COUNT; i++) {
        if (strcmp(inputId, ADMIN_IDS[i]) == 0 &&
            strcmp(inputPwd, ADMIN_PWDS[i]) == 0) {
            isAdmin = 1;
            break;
        }
    }

    if (!isAdmin) {
        printf("账号或密码错误，登录失败！\n");
        system("pause");
        return;
    }

    int choice;
    do {
        system("cls");
        printf(COLOR_YELLOW "====================================================\n");
        printf("              账户管理子系统-管理员菜单\n");
        printf("====================================================\n" COLOR_RESET);
        printf("            *       1. 查询用户信息            *       \n");
        printf("            *       2. 查询用户交易记录        *       \n");
        printf("            *       3. 用户账号销户            *       \n");
        printf("            *       4. 账户冻结                *       \n");
        printf("            *       5. 账户解冻                *       \n");
        printf("            *       0. 退出管理员系统          *       \n");
        printf(COLOR_YELLOW "====================================================\n" COLOR_RESET);
        printf("请输入操作序号：");
        scanf_s("%d", &choice);

        switch (choice) {
        case 1:
            printf("--------------------------------*用户信息查询*--------------------------------\n");
            adminQueryUserInfo();
            break;
        case 2:
            printf("------------------------------*用户交易记录查询*----------------------------\n");
            adminQueryUserTrade();
            break;
        case 3:
            printf("----------------------------------*用户销户*----------------------------------\n");
            adminCloseAccount();
            break;
        case 4:
            printf("----------------------------------*账户冻结*----------------------------------\n");
            adminFreezeAccount();
            break;
        case 5:
            printf("----------------------------------*账户解冻*----------------------------------\n");
            adminUnfreezeAccount();
            break;
        case 0:
            printf("正在退出管理员系统...\n");
            break;
        default:
            printf("无效选项，请重新输入！\n");
            system("pause");
        }
    } while (choice != 0);
}