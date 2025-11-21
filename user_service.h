#ifndef USER_SERVICE_H
#define USER_SERVICE_H

#include "global.h"

#define ADMIN_COUNT 2
const char ADMIN_IDS[ADMIN_COUNT][MAX_ID] = { "admin001", "admin002" };
const char ADMIN_PWDS[ADMIN_COUNT][MAX_PWD] = { "001", "001" };



int initUserList(lpUserNode* head);
void freeUserList(lpUserNode* head);
int initTransactionList(lpTransactionNode* head);
void freeTransactionList(lpTransactionNode* head);
lpUserNode getUsers();
int saveUsers(lpUserNode head);
int registerUser();
lpUserNode loginUser();
int updateUser(lpUserNode updatedUser);
lpUserNode findUser(const char* accountId);

int deposit(lpUserNode user, double amount);
int withdraw(lpUserNode user, double amount);
int transfer(lpUserNode fromUser, const char* toAccountId, double amount);
lpTransactionNode getTransactionsByAccount(const char* fromAccount);
void printTransactionTable(lpTransactionNode transList, const char* accountId);

void adminQueryUserInfo();
void adminQueryUserTrade();
void adminCloseAccount();
void adminFreezeAccount();
void adminUnfreezeAccount();

#endif