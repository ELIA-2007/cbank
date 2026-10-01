#include <include/input.h>

money handleArgs(int* argc, char* argv[])
{
  int opt;

  static struct option long_options[]
  {
    {"help", no_argument, NULL, 'h'},
    {"balance", optional_argument, NULL, 'b'},
    {"history", optional_argument, NULL, 'y'},
    {"spent", required_argument, NULL, 's'},
    {"earnt", required_argument, NULL, 'e'},
    {NULL, 0, NULL, 0}
  };
  
  while ((opt = getopt_long(argc, argv, "hb::y::s:e:")))
  {
    switch (opt)
    {
      case 'h':
      
      case 'b':

      case 'y':

      case 's':

      case 'e':

    }

  }

}
