#pragma once
#include <stdio.h>

#define MAX_ACCCOUNTS 40
#define MAX_NAME_LEN 40

typedef struct
{
  char name[MAX_NAME_LEN];
  long long balance;

} Account;

typedef enum
{
  UNKNOWN_ERROR,
  TOO_MANY_ARGS,
  TOO_FEW_ARGS,
  UNKNOWN_ARGS
} Error;

void initData();
void readAccounts();
void listAccounts();
void help();
void handleError(Error error);
void addAccount(char* name, long long amount);
void rmAccount(char* name);
