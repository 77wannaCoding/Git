#include "menu.h"
#include"tool.h"
#include <stdio.h>
#include <stdlib.h>
#include<windows.h>

// 在欢迎信息前添加加粗效果
#define BOLD "\033[1;46m"
#define RESET "\033[0m"



int main() {

    printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\t\t\t\t\t\t");
    printf(BOLD"*欢迎进入银行卡管理系统*");
    printf(RESET"\n\n\n\n\n\n\n\n\n\n\n\n\n\t\t\t\t\t\t");
    system("pause");
    system("cls");


    int choice;
    do {
        mainMenu();
        scanf_s("%d", &choice);
        clear_input_buffer();

        switch (choice) {
        case 1:
            users();
            break;
        case 2:
            adminMenu();
            break;
        case 0:
            system("cls");
            printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\t\t\t\t\t\t");
            printf("\x1B[33m""*欢迎下次光临，祝您生活愉快*");
            printf(RESET"\n\n\n\n\n\n\n\n\n\n\n\n\n\t\t\t\t\t\t");
            exit(0);
        default:

            printf("无效选择！\n");
            system("pause");
            break;
        }
    } while (choice != 0);

    return 0;
}