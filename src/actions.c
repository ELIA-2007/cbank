#include <actions.h>

void help()
{
  printf("Usage: cbank [OPTION]\n");
  printf("\n");
  printf("Options:\n");
  printf("\n");
  printf("-l, --list                                   list wallets\n");
  printf("-b, --balance=WALLET                         show current balance of a wallet (default all)\n");
  printf("-H, --history                                show transaction history\n");
  printf("-s, --spent=WALLET                           remove money from a wallet\n");
  printf("-e, --earnt==WALLET                          add money to a wallet\n");
  printf("-a, --add=WALLET=AMOUNT                      create a new wallet and specify starting amount (default 0)\n");
  printf("-r, --remove=WALLET                          remove an existing wallet (WARNING removes all the money in it)\n");
  printf("-t, --transfer=AMOUNT=WALLET_FROM=WALLET_TO  transfer a money from a wallet to another\n");
}
