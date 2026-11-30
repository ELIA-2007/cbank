#include "input.h"
#include <stdlib.h>

void handleArgs(int argc, char* argv[])
{
  int opt;
  int option_index = 0;

  static struct option long_options[] =
  {
    {"help", no_argument, NULL, 'h'},
    {"list", no_argument, NULL, 'l'},
    {"balance", optional_argument, NULL, 'b'},
    {"history", optional_argument, NULL, 'H'},
    {"spent", required_argument, NULL, 's'},
    {"earned", required_argument, NULL, 'e'},
    {"newaccount", required_argument, NULL, 'n'},
    {"delete", required_argument, NULL, 'd'},
    {"transfer", required_argument, NULL, 't'},
    {0, 0, 0, 0}
  };
  
  while ((opt = getopt_long(argc, argv, "hlb::H::s:e:n:d:t:", long_options, &option_index)) != -1)
  {
    switch (opt)
    {
      case 'h':
        help();
        break;

      case 'l':
        listAccounts();
        break;
      
      case 'b':
        char* accountName = "";
        if (optind < argc && argv[optind][0] != '-')
        {
          accountName = argv[optind];
          optind++;
        }
        balance(accountName);
        break;

      case 'H':
        break;

      case 's':
        break;

      case 'e':
        break;

      case 'n':
        {
          int amount = 0;
          if (optind < argc && argv[optind][0] != '-')
          {
            amount = atoi(argv[optind]); 
            optind++;
            if (optind < argc && argv[optind][0] != '-')
            {
              handleError(TOO_MANY_ARGS);
              break;
            }
          }

          addAccount(optarg, amount);
          break;
        }

      case 'd':
        break;
      
      case 't':
        break;
      
      default:
        break;
    }

  }
  
  if (optind < argc)
  {
    handleError(UNKNOWN_ARGS);
  }

}
