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
    {"add", required_argument, NULL, 'a'},
    {"remove", required_argument, NULL, 'r'},
    {0, 0, 0, 0}
  };
  
  while ((opt = getopt_long(argc, argv, "hlb::H::s:e:a:r:", long_options, &option_index)) != -1)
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
        break;

      case 'H':
        break;

      case 's':
        break;

      case 'e':
        break;

      case 'a':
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

      case 'r':
        break;

      
      default:
        
    }

  }
  
  if (optind < argc)
  {
    handleError(UNKNOWN_ARGS);
  }

}
