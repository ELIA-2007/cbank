#pragma once

#include <stdio.h>

typedef enum
{
  UNKNOWN_ERROR,
  TOO_MANY_ARGS,
  TOO_FEW_ARGS,
  UNKNOWN_ARGS
} Error;

void help();
void handleError(Error error);
