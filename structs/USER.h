#ifndef USER_H
#define USER_H

typedef struct{
    char name[100];
    char password_hash[65];
    long long int balance;
    bool isAdmin;
} USER;

#endif