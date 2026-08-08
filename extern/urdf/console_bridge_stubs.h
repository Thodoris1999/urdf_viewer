#pragma once

#include "util/common.h"

#include <iostream>

#define CONSOLE_BRIDGE_logError(...)  \
  ERROR(__VA_ARGS__);

#define CONSOLE_BRIDGE_logDebug(...)  \
  DEBUG(__VA_ARGS__);

#define CONSOLE_BRIDGE_logInform(...)  \
  INFO(__VA_ARGS__);

#define CONSOLE_BRIDGE_logWarn(...)  \
  INFO(__VA_ARGS__);
