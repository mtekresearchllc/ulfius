/* Public domain, no copyright. Use at your own risk. */
#ifndef ULFIUS_TEST_LOG_H
#define ULFIUS_TEST_LOG_H

#include <ulfius.h>
#include <stdio.h>
#include <stdlib.h>

static void test_log_callback(void *context, ulfius_log_level_t level, const char *message)
{
  static const char *const names[] = {
    [ULFIUS_LOG_ERROR] = "ERROR", [ULFIUS_LOG_WARNING] = "WARNING",
    [ULFIUS_LOG_INFO] = "INFO", [ULFIUS_LOG_DEBUG] = "DEBUG"
  };
  if (level < ULFIUS_LOG_ERROR || level > ULFIUS_LOG_DEBUG) {
    fprintf(stderr, "Unexpected Ulfius log level %d: %s\n", (int)level, message);
    abort();
  }
  fprintf(context, "[%s] %s\n", names[level], message);
  fflush(context);
}

#endif
