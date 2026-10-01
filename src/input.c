#include <input.h>
#include <functions.h>

void handleArgs(int* argc, char* argv[])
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
    {NULL, 0, NULL, 0}
  };
  
  while ((opt = getopt_long(*argc, argv, "hlb::H::s:e:a:r:", long_options, &option_index)) != -1)
  {
    switch (opt)
    {
      case 'h':
        help();
        break;

      case 'l':
      
      case 'b':

      case 'H':

      case 's':

      case 'e':

      case 'a':

      case 'r':

      
      default:
        
    }

  }
  
  if (optind < *argc)
  {
    handleError(UNKNOWN_ARGS);
  }

}
