#include <functions.h>
#include <string.h>

Account accounts[MAX_ACCCOUNTS];
short accountNum;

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



void help()
{
  printf("Usage: cbank [OPTION]\n");
  printf("\n");
  printf("Options:\n");
  printf("\n");
  printf("-l, --list                                           list wallets\n");
  printf("-b, --balance <account>                              show current balance of a wallet (default all)\n");
  printf("-H, --history                                        show transaction history\n");
  printf("-s, --spent <account> <amount>                       remove money from a wallet\n");
  printf("-e, --earned <account> <amount>                      add money to wallet\n");
  printf("-n, --newaccount <account> <amount>                  create a new wallet and specify starting amount (default 0)\n");
  printf("-d, --delete <account>                               delete an existing wallet (WARNING removes all the money in it)\n");
  printf("-t, --transfer <amount> <from account> <to account>  transfer a money from a wallet to another\n");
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
    printf("INITIALIZING DATA...\n");
    accountNum = 0;
    saveData();
    printf("DATA INITIALIZED\n");
    return;
  }
}

void handleError(Error error)
{
  switch (error)
  {
    case FILE_LOAD_FAIL:
      printf("ERROR: Failed to load data file\n");
      break;
    case UNKNOWN_ERROR:
      printf("An unknown error occurred\n");
      break;
    case TOO_MANY_ARGS:
      printf("ERROR: Too many args were given\n");
      help();
      break;
    case TOO_FEW_ARGS:
      printf("ERROR: Too few args were given\n");
      help();
      break;
    case UNKNOWN_ARGS:
      printf("ERROR: Unknown args were given\n");
      help();
      break;
    case NO_FOUNDS:
      printf("Not enough founds!\n");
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
  if (index == -1) {printf("Account non trovato\n");return;}
  for (int i=index;i<accountNum-1;i++)
  {
    accounts[i] = accounts[i+1];
  }
  accountNum -= 1;
  saveData();
}

void listAccounts()
{
  readAccounts();
  for (int i = 0; i < accountNum; i++)
    printf("%s\n", accounts[i].name);
}

void balance(char* name)
{
  readAccounts();
  if (!strcmp(name, ""))
  {
  float tot = 0.0f;
  for (int i = 0; i < accountNum; i++)
  {
    printf("%s: %.2f€\n", accounts[i].name, accounts[i].balance);
    tot += accounts[i].balance;
  }
    printf("TOT: %.2f€\n", tot);
  } else {
    for (int i = 0; i < accountNum; i++)
    {
      if (!strcmp(name, accounts[i].name)) {
        printf("%s: %.2f€\n", accounts[i].name, accounts[i].balance);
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
  if (index == -1){printf("account %s not found\n", name);return;}
  saveData();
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
  if (index == -1) {printf("account %s not found", name);return;}
  if (amount > accounts[index].balance) {handleError(NO_FOUNDS);return;}
  accounts[index].balance -= amount;
  saveData();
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
  if (indexFrom==-1){printf("account %s not found\n", nameFrom);return;}
  if (indexTo==-1){printf("account %s not found\n", nameTo);return;}
  if (amount > accounts[indexFrom].balance) {handleError(NO_FOUNDS);return;}
  accounts[indexFrom].balance -= amount;
  accounts[indexTo].balance += amount;
  saveData();
}
