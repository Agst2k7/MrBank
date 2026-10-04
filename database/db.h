#ifndef DB_H
#define DB_H

#include "../structs/USER.h"

void createUser(char* username, char* password);

void makeAdmin(USER admin_user,char* target_username);

USER getUser(char* username);



#endif