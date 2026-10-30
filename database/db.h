#ifndef DB_H
#define DB_H

#include "../structs/GERENTE.h"
#include "../structs/CONTA.h"
#include "../structs/CLIENTE.h"

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

void createUser(char* username, char* password);

//void makeAdmin(USER admin_user,char* target_username);

//USER getUser(char* username);

void init_db_test();

GERENTE getGerenteByUsername(char *username);



#endif