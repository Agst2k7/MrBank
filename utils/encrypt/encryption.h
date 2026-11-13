#ifndef ENCRYPTION_H
#define ENCRYPTION_H

#include <time.h>
#include <stdlib.h>
#include <string.h>

void stringToSHA256(const char *input, unsigned char *result);

void generateSalt(unsigned char *salt);

void stringToSHA256_SALT(const char *input, const unsigned char *salt, unsigned char *result);

#endif