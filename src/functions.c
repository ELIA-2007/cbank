#include <functions.h>
#include <string.h>

Account accounts[MAX_ACCCOUNTS];
short accountNum;


void help()
{
  printf("Usage: cbank [OPTION]\n");
  printf("\n");
  printf("Options:\n");
  printf("\n");
  printf("-l, --list                                           list wallets\n");
  printf("-b, --balance <account>                              show current balance of a wallet (default all)\n");
  printf("-H, --history                                        show transaction history\n");
  printf("-s, --spent <account>                                remove money from a wallet\n");
  printf("-e, --earned <account>                               add money to a wallet\n");
  printf("-a, --add <account name> <amount>                    create a new wallet and specify starting amount (default 0)\n");
  printf("-r, --remove <account>                               remove an existing wallet (WARNING removes all the money in it)\n");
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
    
    dataFile = fopen("data.bin", "wb");

    fwrite(&accountNum, sizeof(accountNum), 1, dataFile);
    fwrite(&accounts, sizeof(Account), accountNum, dataFile);

    printf("DATA INITIALIZED\n");

    fclose(dataFile);
    return;
  }
}

void handleError(Error error)
{
  switch (error)
  {
    case UNKNOWN_ERROR:
      printf("An unknown error occurred\n");
      printf("Code exited with code 1\n");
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
  }
}

void readAccounts()
{
  FILE *dataFile = fopen("data.bin", "rb");
  if (dataFile != NULL)
  {
    fread(&accountNum, sizeof(accountNum), 1, dataFile);
    fread(&accounts, sizeof(Account), accountNum, dataFile);
  }
  else
  {
    printf("couldn't read file");
  }
  fclose(dataFile);
}

void addAccount(char* name, long long amount)
{
  amount = amount * 100;

  readAccounts();

  FILE *dataFile = fopen("data.bin", "wb");

  Account new_acc;
  strcpy(new_acc.name, name);
  new_acc.balance = amount;

  accounts[accountNum] = new_acc;
  accountNum ++;

  fwrite(&accountNum, sizeof(accountNum), 1, dataFile);
  fwrite(&accounts, sizeof(Account), accountNum, dataFile);

  fclose(dataFile);
}

void listAccounts()
{
  readAccounts();
  for (int i = 0; i < accountNum; i++)
    printf("%s\n", accounts[i].name);
}
