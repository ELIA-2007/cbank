#include <include/actions.h>

void help()
{
  printf("Usage: cbank [OPTION]\n");
  printf("\n");
  printf("Options:\n");
  printf("\n");
  printf("-l, --list                                   list wallets");
  printf("-b, --balance=WALLET                         show current balance of a wallet (default all)");
  printf("-H, --history                                show transaction history");
  printf("-s, --spent=WALLET                           remove money from a wallet ");
  printf("-e, --earnt==WALLET                          add money to a wallet");
  printf("-a, --add=WALLET=AMOUNT                      create a new wallet and specify starting amount (default 0)");
  printf("-r, --remove=WALLET                          remove an existing wallet (WARNING removes all the money in it)");
  printf("-t, --transfer=AMOUNT=WALLET_FROM=WALLET_TO  transfer a money from a wallet to another");
}
