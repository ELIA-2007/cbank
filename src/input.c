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
      case 'e':
        char *accountS = optarg;
        if (optind >= argc || argv[optind][0] == '-')
        {
          handleError(TOO_FEW_ARGS);
          break;
        }
        char *endptr = NULL;
        float amountS = strtof(argv[optind], &endptr);
        optind++;
        if (*endptr != '\0' || amountS <= 0.0f)
        {
          handleError(UNKNOWN_ARGS);
          break;
        }
        if (opt == 's')
          spend(accountS, amountS);
        else
          earn(accountS, amountS);
        break;

      case 'n':
        {
          float amountN = 0.0f;
          if (optind < argc && argv[optind][0] != '-')
          {
            char* endptrN = NULL;
            amountN = strtof(argv[optind], &endptrN);
            optind++;
            if (*endptrN != '\0' || amountN < 0.0f)
            {
              handleError(UNKNOWN_ARGS);
              break;
            }
            if (optind < argc && argv[optind][0] != '-')
            {
              handleError(TOO_MANY_ARGS);
              break;
            }
          }

          addAccount(optarg, amountN);
          break;
        }

      case 'd':
        char* accountD = optarg;
        if (optind < argc && argv[optind][0] != '-')
        {
          handleError(TOO_MANY_ARGS);
          break;
        }
        rmAccount(accountD);
        break;
      
      case 't':
        char* accountFrom = optarg;

        if (optind >= argc || argv[optind][0] == '-')
        {
          handleError(TOO_FEW_ARGS);
          break;
        }
        char* accountTo = argv[optind];
        optind++;

        if (optind >= argc || argv[optind][0] == '-')
        {
          handleError(TOO_FEW_ARGS);
          break;
        }
        char* endptrT = NULL;
        float amountT = strtof(argv[optind], &endptrT);
        optind++;
        if (*endptrT != '\0' || amountT <= 0.0f)
        {
          handleError(UNKNOWN_ARGS);
          break;
        }
        transfer(accountFrom, accountTo, amountT);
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
