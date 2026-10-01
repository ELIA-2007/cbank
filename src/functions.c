#include <functions.h>

void help()
{
  printf("Usage: cbank [OPTION]\n");
  printf("\n");
  printf("Options:\n");
  printf("\n");
  printf("-l, --list                                         list wallets\n");
  printf("-b, --balance <wallet>                             show current balance of a wallet (default all)\n");
  printf("-H, --history                                      show transaction history\n");
  printf("-s, --spent <wallet>                               remove money from a wallet\n");
  printf("-e, --earned <wallet>                              add money to a wallet\n");
  printf("-a, --add <wallet> <amount>                        create a new wallet and specify starting amount (default 0)\n");
  printf("-r, --remove <wallet>                              remove an existing wallet (WARNING removes all the money in it)\n");
  printf("-t, --transfer <amount> <from wallet> <to wallet>  transfer a money from a wallet to another\n");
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
