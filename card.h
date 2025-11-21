#ifndef GLOBAL_H
#define GLOBAL_H

#include <time.h>
#include <stdbool.h>

#define MAX_NAME 50
#define MAX_ID 20
#define MAX_PWD 20
#define MAX_LINE 1024

typedef enum {
    NORMAL = 0,
    FROZEN = 1,
    CANCELLED = 2
} AccountStatus;

typedef enum {
    DEPOSIT = 0,
    WITHDRAW = 1,
    TRANSFER = 2
} TransType;

typedef struct {
    char username[MAX_NAME];
    char accountId[MAX_ID];
    char password[MAX_PWD];
    double balance;
    AccountStatus status;
    time_t createTime;
} User;

typedef struct UserNode {
    User data;
    struct UserNode* next;
} UserNode, * lpUserNode;

typedef struct {
    char adminId[MAX_ID];
    char password[MAX_PWD];
} Admin;

typedef struct AdminNode {
    Admin data;
    struct AdminNode* next;
} AdminNode, * lpAdminNode;

typedef struct {
    char fromAccount[MAX_ID];
    char toAccount[MAX_ID];
    double amount;
    TransType type;
    time_t transTime;
} Transaction;

typedef struct TransactionNode {
    Transaction data;
    struct TransactionNode* next;
} TransactionNode, * lpTransactionNode;

#endif