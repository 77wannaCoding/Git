#include "user_service.h"
#include "tool.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#define _CRT_SECURE_NO_WARNINGS



// 初始化用户链表
int initUserList(lpUserNode* head) {
    *head = (lpUserNode)malloc(sizeof(UserNode));
    if (*head == NULL) return 0;
    memset(*head, 0, sizeof(UserNode));
    (*head)->next = NULL;
    return 1;
}

// 释放用户链表
void freeUserList(lpUserNode* head) {
    if (head == NULL || *head == NULL) return;
    lpUserNode curr = *head;
    while (curr != NULL) {
        lpUserNode temp = curr;
        curr = curr->next;
        free(temp);
    }
    *head = NULL;
}

// 初始化交易记录链表
int initTransactionList(lpTransactionNode* head) {
    *head = (lpTransactionNode)malloc(sizeof(TransactionNode));
    if (*head == NULL) return 0;
    memset(*head, 0, sizeof(TransactionNode));
    (*head)->next = NULL;
    return 1;
}

// 释放交易记录链表
void freeTransactionList(lpTransactionNode* head) {
    if (head == NULL || *head == NULL) return;
    lpTransactionNode curr = *head;
    while (curr != NULL) {
        lpTransactionNode temp = curr;
        curr = curr->next;
        free(temp);
    }
    *head = NULL;
}

// 链表构建逻辑
lpUserNode getUsers() {
    lpUserNode head = NULL;
    if (!initUserList(&head)) return NULL;
    FILE* fp = NULL;

    errno_t err = fopen_s(&fp, USER_FILE, "rb");
    if (err != 0 || fp == NULL) {
        return head;
    }
    lpUserNode tail = head;
    User userData;
    while (fread(&userData, sizeof(User), 1, fp) == 1) {
        lpUserNode newNode = (lpUserNode)malloc(sizeof(UserNode));
        if (!newNode) continue;
        newNode->data = userData;
        newNode->next = NULL;
        // 修复：判断条件反转，正确添加节点到链表尾部
        if (head->next == NULL) {
            head->next = newNode;
        }
        else {
            tail->next = newNode;
        }
        tail = newNode;
    }
    fclose(fp);
    return head;
}

// 保存用户链表
int saveUsers(lpUserNode head) {
    if (!head || !head->next) return 0;
    FILE* fp = NULL;
    errno_t err = fopen_s(&fp, USER_FILE, "wb");
    if (err != 0 || fp == NULL) {
        return 0;
    }
    lpUserNode p = head->next;
    while (p) {
        fwrite(&p->data, sizeof(User), 1, fp);
        p = p->next;
    }
    fclose(fp);
    return 1;
}

//注册功能
int registerUser() {
    char account[MAX_ID], pwd[MAX_PWD], name[MAX_NAME];
    printf("请输入账号（最多10位）：");
    scanf_s("%s", account, (unsigned)_countof(account));
    if (strlen(account) > 10) {
        printf("账号长度不能超过10位！\n");
        return 0;
    }
    lpUserNode head = getUsers();
    lpUserNode p = head->next;
    while (p) {
        if (strcmp(p->data.accountId, account) == 0) {
            freeUserList(&head);
            printf("该账号已存在！\n");
            return 0;
        }
        p = p->next;
    }
    printf("请输入密码：");
    scanf_s("%s", pwd, (unsigned)_countof(pwd));
    printf("请输入姓名：");
    scanf_s("%s", name, (unsigned)_countof(name));
    lpUserNode newNode = (lpUserNode)malloc(sizeof(UserNode));
    if (!newNode) {
        freeUserList(&head);
        return 0;
    }
    
    strcpy_s(newNode->data.username, MAX_NAME, name);
    strcpy_s(newNode->data.accountId, MAX_ID, account);
    strcpy_s(newNode->data.password, MAX_PWD, pwd);
    newNode->data.balance = 0.0;
    newNode->data.status = NORMAL;
    newNode->data.createTime = time(NULL);
    newNode->next = NULL;
    lpUserNode tail = head;
    while (tail->next) tail = tail->next;
    tail->next = newNode;
    int res = saveUsers(head);
    freeUserList(&head);
    if (res) printf("注册成功！\n");
    return res;
}

// 登录功能（已优化状态提示）
lpUserNode loginUser() {
    char account[MAX_ID], password[MAX_PWD];
    printf("请输入账号：");
    scanf_s("%s", account, (unsigned)_countof(account));
    printf("请输入密码：");
    scanf_s("%s", password, (unsigned)_countof(password));

    lpUserNode head = getUsers();
    lpUserNode p = head->next;
    lpUserNode result = NULL;

    while (p) {
        // 首先检查账号和密码是否匹配
        if (strcmp(p->data.accountId, account) == 0 &&
            strcmp(p->data.password, password) == 0) {

            // 账号密码正确，再检查账户状态
            if (p->data.status == NORMAL) {
                printf("登录成功！\n");
                // 复制用户数据到新节点，避免野指针
                result = (lpUserNode)malloc(sizeof(UserNode));
                if (result != NULL) {
                    memcpy(&(result->data), &(p->data), sizeof(User));
                    result->next = NULL;
                }
            }
            else {
                // 根据不同的状态码，给出具体的失败原因
                printf("登录失败：");
                switch (p->data.status) {
                case FROZEN:
                    printf("账户已被冻结。\n");
                    break;
                case CANCELLED:
                    printf("账户已注销。\n");
                    break;
                default:
                    printf("账户状态异常。\n");
                }
            }
            // 找到匹配用户后，无论成功失败，都跳出循环
            break;
        }
        p = p->next;
    }

    // 如果循环结束后 result 仍为 NULL，说明没有找到账号密码匹配的用户
    if (result == NULL && p == NULL) {
        printf("登录失败：账号或密码错误。\n");
    }

    freeUserList(&head); // 释放原链表
    return result;
}

// 更新用户信息
int updateUser(lpUserNode updatedUser) {
    if (!updatedUser) return 0;
    lpUserNode head = getUsers();
    lpUserNode p = head;
    while (p->next) {
        if (strcmp(p->next->data.accountId, updatedUser->data.accountId) == 0) {
            memcpy(&(p->next->data), &(updatedUser->data), sizeof(User));
            int res = saveUsers(head);
            freeUserList(&head);
            return res;
        }
        p = p->next;
    }
    freeUserList(&head);
    return 0;
}

// 查找用户
lpUserNode findUser(const char* accountId) {
    lpUserNode head = getUsers();
    lpUserNode p = head->next;
    lpUserNode target = NULL;
    while (p) {
        if (strcmp(p->data.accountId, accountId) == 0) {
            // 修复：复制目标用户数据，避免野指针
            target = (lpUserNode)malloc(sizeof(UserNode));
            if (target != NULL) {
                memcpy(&(target->data), &(p->data), sizeof(User));
                target->next = NULL;
            }
            break;
        }
        p = p->next;
    }
    freeUserList(&head);
    return target;
}

// 存款功能
int deposit(lpUserNode user, double amount) {
    if (!user || amount <= 0) return 0;
    user->data.balance += amount;

    // 生成存款交易记录
    Transaction trans = { 0 };
    strcpy_s(trans.fromAccount, "");       // 存款无转出方
    strcpy_s(trans.toAccount, user->data.accountId); // 存入当前账户
    trans.type = DEPOSIT;
    trans.amount = amount;
    trans.transTime = time(NULL);

    // 写入trade.bin
    FILE* fp = NULL;
    errno_t err = fopen_s(&fp, TRADE_FILE, "ab");
    if (err == 0 && fp != NULL) {
        fwrite(&trans, sizeof(Transaction), 1, fp);
        fclose(fp);
    }

    return updateUser(user);
}

// 取款功能
int withdraw(lpUserNode user, double amount) {
    if (!user || amount <= 0 || user->data.balance < amount) return 0;
    user->data.balance -= amount;

    // 生成取款交易记录
    Transaction trans = { 0 };
    strcpy_s(trans.fromAccount, user->data.accountId); // 从当前账户取出
    strcpy_s(trans.toAccount, "");       // 取款无转入方
    trans.type = WITHDRAW;
    trans.amount = amount;
    trans.transTime = time(NULL);

    // 写入trade.bin
    FILE* fp = NULL;
    errno_t err = fopen_s(&fp, TRADE_FILE, "ab");
    if (err == 0 && fp != NULL) {
        fwrite(&trans, sizeof(Transaction), 1, fp);
        fclose(fp);
    }

    return updateUser(user);
}

// 转账功能
int transfer(lpUserNode fromUser, const char* toAccountId, double amount) {
    if (!fromUser || !toAccountId || amount <= 0 || fromUser->data.balance < amount) {
        return 0;
    }
    lpUserNode toUser = findUser(toAccountId);
    if (!toUser) {
        printf("目标账户不存在！\n");
        return 0;
    }
    fromUser->data.balance -= amount;
    toUser->data.balance += amount;
    if (!updateUser(fromUser) || !updateUser(toUser)) {
        return 0;
    }
    FILE* fp = NULL;
    errno_t err = fopen_s(&fp, TRADE_FILE, "ab");
    if (err != 0 || fp == NULL) {
        return 0;
    }
    Transaction trans = { 0 };
    strcpy_s(trans.fromAccount, fromUser->data.accountId);
    strcpy_s(trans.toAccount, toAccountId);
    trans.amount = amount;
    trans.type = TRANSFER;
    trans.transTime = time(NULL);
    fwrite(&trans, sizeof(Transaction), 1, fp);
    fclose(fp);
    free(toUser); // 释放转账目标用户的临时节点（修正：原freeUserList错误，改为free单个节点）
    return 1;
}

// 根据fromAccount查询交易记录（核心函数）
// 根据账号查询所有相关交易记录（无论是转出还是转入）
lpTransactionNode getTransactionsByAccount(const char* accountId) {
    lpTransactionNode head = NULL;
    if (!initTransactionList(&head)) {
        printf("交易记录初始化失败！\n");
        return NULL;
    }
    FILE* fp = NULL;
    errno_t err = fopen_s(&fp, TRADE_FILE, "rb");
    if (err != 0 || fp == NULL) {
        // 文件不存在或打开失败，视为暂无交易记录
        return head;
    }
    lpTransactionNode tail = head;
    Transaction transData;
    // 循环读取trade.bin中的所有交易记录
    while (fread(&transData, sizeof(Transaction), 1, fp) == 1) {
        // 筛选出 accountId 是付款方或收款方的记录
        if (strcmp(transData.fromAccount, accountId) == 0 ||
            strcmp(transData.toAccount, accountId) == 0) {

            lpTransactionNode newNode = (lpTransactionNode)malloc(sizeof(TransactionNode));
            if (!newNode) {
                printf("内存分配失败，跳过一条交易记录。\n");
                continue;
            }
            newNode->data = transData;
            newNode->next = NULL;
            tail->next = newNode;
            tail = newNode;
        }
    }
    fclose(fp);
    return head;
}


// 表格形式输出交易记录，并明确显示对方账户和交易方向
void printTransactionTable(lpTransactionNode transList, const char* accountId) {
    if (!transList || !transList->next) {
        printf("未查询到相关交易记录！\n");
        return;
    }
    char timeBuf[MAX_LINE];
    // 表格表头（适配存款/取款类型）
    printf("=========================================================================================\n");
    printf("%-20s %-10s %-12s %-20s %-10s\n",
        "交易时间", "交易类型", "交易方向", "对方账户", "交易金额（元）");
    printf("=========================================================================================\n");
    // 遍历输出交易记录
    lpTransactionNode p = transList->next;
    while (p) {
        timeToString(p->data.transTime, timeBuf);

        const char* transTypeStr = "";
        const char* directionStr = "";
        const char* counterpartyAccount = "";

        switch (p->data.type) {
        case DEPOSIT:
            transTypeStr = "存款";
            directionStr = "存入";
            counterpartyAccount = "银行";
            break;
        case WITHDRAW:
            transTypeStr = "取款";
            directionStr = "取出";
            counterpartyAccount = "银行";
            break;
        case TRANSFER:
            transTypeStr = "转账";
            if (strcmp(p->data.fromAccount, accountId) == 0) {
                directionStr = "转出";
                counterpartyAccount = p->data.toAccount;
            }
            else {
                directionStr = "转入";
                counterpartyAccount = p->data.fromAccount;
            }
            break;
        default:
            transTypeStr = "未知";
            directionStr = "未知";
            counterpartyAccount = "未知";
        }

        // 格式化输出表格内容
        printf("%-20s %-10s %-12s %-20s %-10.2f\n",
            timeBuf,
            transTypeStr,
            directionStr,
            counterpartyAccount,
            p->data.amount);
        p = p->next;
    }
    printf("=========================================================================================\n");
}



//管理员功能函数


//查询用户信息
void adminQueryUserInfo() {
    char accountId[MAX_ID];
    printf("请输入要查询的用户账号：");
    scanf_s("%s", accountId, (unsigned)_countof(accountId));

    lpUserNode user = findUser(accountId);
    if (!user) {
        printf("未找到账号为【%s】的用户\n", accountId);
        system("pause");
        return;
    }

    // 格式化输出用户信息
    char statusStr[20], timeBuf[MAX_LINE];
    switch (user->data.status) {
    case NORMAL: strcpy_s(statusStr, "正常"); break;
    case FROZEN: strcpy_s(statusStr, "冻结"); break;
    case CANCELLED: strcpy_s(statusStr, "已注销"); break;
    default: strcpy_s(statusStr, "未知");
    }
    timeToString(user->data.createTime, timeBuf);

    printf("\n==================== 用户信息详情 ====================\n");
    printf("账号：%s\n", user->data.accountId);
    printf("姓名：%s\n", user->data.username);
    printf("余额：%.2f 元\n", user->data.balance);
    printf("状态：%s\n", statusStr);
    printf("创建时间：%s\n", timeBuf);
    printf("=======================================================\n");

    free(user);
    system("pause");
}


//查询用户交易记录
void adminQueryUserTrade() {
    char accountId[MAX_ID];
    printf("请输入要查询的用户账号：");
    scanf_s("%s", accountId, (unsigned)_countof(accountId));

    // 验证用户是否存在
    lpUserNode user = findUser(accountId);
    if (!user) {
        printf("未找到账号为【%s】的用户\n", accountId);
        free(user);
        system("pause");
        return;
    }
    free(user);

    // 查询并打印交易记录
    lpTransactionNode transList = getTransactionsByAccount(accountId);
    printf("\n==================== %s 的交易记录 ====================\n", accountId);
    printTransactionTable(transList, accountId);
    freeTransactionList(&transList);

    system("pause");
}

//账号注销
void adminCloseAccount() {
    char accountId[MAX_ID];
    printf("请输入要销户的用户账号：");
    scanf_s("%s", accountId, (unsigned)_countof(accountId));

    // 验证用户是否存在
    lpUserNode user = findUser(accountId);
    if (!user) {
        printf("未找到账号为【%s】的用户\n", accountId);
        free(user);
        system("pause");
        return;
    }
    free(user);

    // 二次确认
    printf("警告：销户后用户数据将永久删除，是否继续？(Y/N)：");
    char confirm;
    scanf_s(" %c", &confirm, 1);
    if (confirm != 'Y' && confirm != 'y') {
        printf("销户操作已取消\n");
        system("pause");
        return;
    }

    // 重建用户链表（排除要销户的用户）
    lpUserNode head = getUsers();
    lpUserNode prev = head;
    lpUserNode curr = head->next;
    int isDeleted = 0;

    while (curr) {
        if (strcmp(curr->data.accountId, accountId) == 0) {
            prev->next = curr->next;
            free(curr);
            isDeleted = 1;
            break;
        }
        prev = curr;
        curr = curr->next;
    }

    // 保存修改后的用户列表
    if (isDeleted && saveUsers(head)) {
        printf("账号【%s】已成功销户\n", accountId);
    }
    else {
        printf("销户失败，请稍后重试\n");
    }

    freeUserList(&head);
    system("pause");
}

//冻结账户
void adminFreezeAccount() {
    char accountId[MAX_ID];
    printf("请输入要冻结的用户账号：");
    scanf_s("%s", accountId, (unsigned)_countof(accountId));

    // 验证用户是否存在
    lpUserNode user = findUser(accountId);
    if (!user) {
        printf("未找到账号为【%s】的用户\n", accountId);
        free(user);
        system("pause");
        return;
    }

    // 检查当前状态
    if (user->data.status == FROZEN) {
        printf("账号【%s】已处于冻结状态，无需重复操作\n", accountId);
        free(user);
        system("pause");
        return;
    }

    // 执行冻结
    user->data.status = FROZEN;
    if (updateUser(user)) {
        printf("账号【%s】已成功冻结\n", accountId);
    }
    else {
        printf("冻结操作失败\n");
    }

    free(user);
    system("pause");
}

//账户解冻
void adminUnfreezeAccount() {
    char accountId[MAX_ID];
    printf("请输入要解冻的用户账号：");
    scanf_s("%s", accountId, (unsigned)_countof(accountId));

    // 验证用户是否存在
    lpUserNode user = findUser(accountId);
    if (!user) {
        printf("未找到账号为【%s】的用户\n", accountId);
        free(user);
        system("pause");
        return;
    }

    // 检查当前状态
    if (user->data.status == NORMAL) {
        printf("账号【%s】已处于正常状态，无需解冻\n", accountId);
        free(user);
        system("pause");
        return;
    }

    // 执行解冻
    user->data.status = NORMAL;
    if (updateUser(user)) {
        printf("账号【%s】已成功解冻\n", accountId);
    }
    else {
        printf("解冻操作失败\n");
    }

    free(user);
    system("pause");
}