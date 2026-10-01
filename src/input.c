#include <input.h>
#include <actions.h>

money handleArgs(int* argc, char* argv[])
{
  int opt;

  static struct option long_options[] =
  {
    {"help", no_argument, NULL, 'h'},
    {"list", no_argument, NULL, 'l'},
    {"balance", optional_argument, NULL, 'b'},
    {"history", optional_argument, NULL, 'H'},
    {"spent", required_argument, NULL, 's'},
    {"earnt", required_argument, NULL, 'e'},
    {"add", required_argument, NULL, 'a'},
    {"remove", required_argument, NULL, 'r'},
    {NULL, 0, NULL, 0}
  };
  
  while ((opt = getopt_long(*argc, argv, "hb::y::s:e:", long_options, NULL)) != -1)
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

    }

  }
  return NOTHING;
}
