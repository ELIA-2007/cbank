#pragma once

#include <stdio.h>
#include <getopt.h>

typedef enum
{
  READ_SUCCESS = 0,
  MODIFY_SUCCESS,
  TOO_MANY_ARGS_ERROR,
  ARGS_REQUIRED_ERROR,
  NOTHING,
} money;

money handleArgs(int* argc, char* argv[]);
