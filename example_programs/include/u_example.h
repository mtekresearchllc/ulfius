/* Ulfius example programs
 * Copyright 2018-2022 Nicolas Mora <mail@babelouest.org>
 * Logging callback declaration by Michael Miller, 2026.
 * SPDX-License-Identifier: MIT */
#ifndef U_EXAMPLE_H
#define U_EXAMPLE_H

#include <ulfius.h>

/**
 * @brief write a diagnostic to an application-owned FILE stream
 *
 * @param user_data FILE pointer that remains open until hook unregistration
 * @param level diagnostic severity
 * @param message borrowed diagnostic text
 */
void u_example_log_callback(void *user_data, ulfius_log_level_t level,
        const char *message);

#endif
