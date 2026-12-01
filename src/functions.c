#include <functions.h>
#include <string.h>

Account accounts[MAX_ACCCOUNTS];
Description descriptions;
short accountNum;
short descriptionNum;

static void saveData()
{
  FILE *dataFile = fopen("data.bin", "wb");
  if (dataFile == NULL)
  {
    handleError(FILE_LOAD_FAIL);
    return;
  }
  fwrite(&accountNum, sizeof(accountNum), 1, dataFile);
  fwrite(&accounts, sizeof(Account), accountNum, dataFile);
  fclose(dataFile);
}

static void readAccounts()
{
  FILE *dataFile = fopen("data.bin", "rb");
  if (dataFile == NULL)
  {
    handleError(FILE_LOAD_FAIL);
    return;
  }

  fread(&accountNum, sizeof(accountNum), 1, dataFile);
  fread(&accounts, sizeof(Account), accountNum, dataFile);
  
  fclose(dataFile);
}

static void printAccount(Account account)
{
  if (account.balance < 100) printf(CYAN "%s: " RED "%.2f€" RESET_COLOR "\n", account.name, account.balance);
  else if (account.balance > 300) printf(CYAN "%s: " GREEN "%.2f€" RESET_COLOR "\n", account.name, account.balance);
  else printf(CYAN "%s: " ORANGE "%.2f€" RESET_COLOR "\n", account.name, account.balance);
}
void help()
{
  printf("Usage: cbank [OPTION]\n");
  printf("\n");
  printf("Options:\n");
  printf("\n");
  printf(GREEN "-l, --list" RESET_COLOR "                                           list wallets\n");
  printf(GREEN "-b, --balance <account>" RESET_COLOR "                              show current balance of a wallet (default all)\n");
  printf(GREEN "-H, --history" RESET_COLOR "                                        show transaction history\n");
  printf(GREEN "-s, --spent <account> <amount>" RESET_COLOR "                       remove money from a wallet\n");
  printf(GREEN "-e, --earned <account> <amount>" RESET_COLOR "                      add money to wallet\n");
  printf(GREEN "-n, --newaccount <account> <amount>" RESET_COLOR "                  create a new wallet and specify starting amount (default 0)\n");
  printf(GREEN "-d, --delete <account>" RESET_COLOR "                               delete an existing wallet (WARNING removes all the money in it)\n");
  printf(GREEN "-t, --transfer <amount> <from account> <to account>" RESET_COLOR "  transfer a money from a wallet to another\n");
}

void initData()
{
  FILE *dataFile = fopen("data.bin", "rb");
  if (dataFile != NULL)
  {
    fclose(dataFile);
    return;
  }
  else
  {
    printf(GREEN"INITIALIZING DATA..."RESET_COLOR"\n");
    accountNum = 0;
    saveData();
    printf(GREEN"DATA INITIALIZED"RESET_COLOR"\n");
    return;
  }
}

void handleError(Error error)
{
  switch (error)
  {
    case FILE_LOAD_FAIL:
      printf(RED "ERROR: Failed to load data file" RESET_COLOR "\n");
      break;
    case UNKNOWN_ERROR:
      printf(RED "An unknown error occurred" RESET_COLOR "\n");
      break;
    case TOO_MANY_ARGS:
      printf(RED "ERROR: Too many args were given" RESET_COLOR "\n");
      help();
      break;
    case TOO_FEW_ARGS:
      printf(RED "ERROR: Too few args were given" RESET_COLOR "\n");
      help();
      break;
    case UNKNOWN_ARGS:
      printf(RED "ERROR: Unknown args were given" RESET_COLOR "\n");
      help();
      break;
    case NO_FOUNDS:
      printf(RED "Not enough founds!" RESET_COLOR "\n");
      break;
  }
}

void addAccount(char* name, float amount)
{
  readAccounts();
  Account new_acc;
  strcpy(new_acc.name, name);
  new_acc.balance = amount;
  accounts[accountNum] = new_acc;
  accountNum++;
  saveData();
  printf(MAGENTA "account \"" GREEN "%s" MAGENTA "\" added" RESET_COLOR "\n", name);
}

void rmAccount(char* name)
{
  int index = -1;
  readAccounts();
  for (int i=0;i<accountNum;i++)
  {
    if (!strcmp(accounts[i].name, name))
    {
      index = i;
    }  
  }
  if (index == -1) {printf(RED "Account \"%s\" not found" RESET_COLOR "\n", name);return;}
  for (int i=index;i<accountNum-1;i++)
  {
    accounts[i] = accounts[i+1];
  }
  accountNum -= 1;
  saveData();
  printf(MAGENTA "account \"" GREEN "%s" MAGENTA "\" removed" RESET_COLOR "\n", name);
}

void listAccounts()
{
  readAccounts();
  for (int i = 0; i < accountNum; i++)
    printf(GREEN "%s" RESET_COLOR "\n", accounts[i].name);
}

void balance(char* name)
{
  readAccounts();
  if (!strcmp(name, ""))
  {
    float tot = 0.0f;
    for (int i = 0; i < accountNum; i++)
    {
      printAccount(accounts[i]);
      tot += accounts[i].balance;
    }
      printf(GREEN "TOT: %.2f€" RESET_COLOR "\n", tot);
  } else {
    for (int i = 0; i < accountNum; i++)
    {
      if (!strcmp(name, accounts[i].name)) {
        printAccount(accounts[i]);
        break;
      }
    }
  }
}

void earn(char* name, float amount)
{
  int index=-1;
  readAccounts();
  for (int i=0;i<accountNum;i++)
  {
    if (!strcmp(accounts[i].name, name))
    {
      accounts[i].balance += amount;
      index = i;
    }
  }
  if (index == -1){printf(RED "account %s not found" RESET_COLOR "\n", name);return;}
  saveData();
  printf(GREEN "%f€ " MAGENTA "added to " GREEN "\"%s\"" RESET_COLOR "\n", amount, name);
}

void spend(char* name, float amount)
{
  readAccounts();
  int index=-1;
  for (int i=0;i<accountNum;i++)
  {
    if (!strcmp(accounts[i].name, name))
    {
      index = i;
    }
  }
  if (index == -1) {printf("account " RED "%s" RESET_COLOR " not found\n", name);return;}
  if (amount > accounts[index].balance) {handleError(NO_FOUNDS);return;}
  accounts[index].balance -= amount;
  saveData();
  printf(RED "%f€ " MAGENTA "removed from " GREEN "\"%s\"" RESET_COLOR "\n", amount, name);
}

void transfer(char* nameFrom, char* nameTo, float amount)
{
  int indexFrom=-1, indexTo=-1;
  readAccounts();
  for (int i=0;i<accountNum;i++)
  {
    if (!strcmp(accounts[i].name, nameFrom)) indexFrom = i;
    if (!strcmp(accounts[i].name, nameTo)) indexTo = i;
  }
  if (indexFrom==-1) {printf("account " RED "%s" RESET_COLOR " not found\n", nameFrom);return;}
  if (indexTo==-1) {printf("account " RED "%s" RESET_COLOR " not found\n", nameTo);return;}
  if (amount > accounts[indexFrom].balance) {handleError(NO_FOUNDS);return;}
  accounts[indexFrom].balance -= amount;
  accounts[indexTo].balance += amount;
  saveData();
  printf(GREEN "%f€ " MAGENTA "transfered from " GREEN "\"%s\" " MAGENTA "to " GREEN "%s" RESET_COLOR "\n", amount, nameFrom, nameTo);
}
