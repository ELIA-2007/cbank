#pragma once
#include <stdio.h>

#define MAX_ACCCOUNTS 40
#define MAX_NAME_LEN 40

typedef struct
{
  char name[MAX_NAME_LEN];
  float balance;
} Account;

typedef enum
{
  FILE_LOAD_FAIL,
  UNKNOWN_ERROR,
  TOO_MANY_ARGS,
  TOO_FEW_ARGS,
  UNKNOWN_ARGS,
  NO_FOUNDS
} Error;

void initData();
void listAccounts();
void help();
void handleError(Error error);
void addAccount(char* name, float amount);
void rmAccount(char* name);
void balance(char* name);
void earn(char* name, float amount);
void spend(char* name, float amount);
void transfer(char* nameFrom, char* nameTo, float amount);
