#pragma once
#include <stdio.h>
#define RED    "\033[31m"
#define GREEN  "\033[32m"
#define ORANGE "\033[33m"
#define CYAN   "\033[36m"
#define MAGENTA "\033[35m"
#define RESET_COLOR  "\033[0m"
#define MAX_ACCCOUNTS 40
#define MAX_NAME_LEN 40
#define MAX_TRANS_DESCRIPTION 1024

typedef char Description[MAX_TRANS_DESCRIPTION];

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
