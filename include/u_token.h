/* private token helpers
 * SPDX-License-Identifier: LGPL-2.1-only */
#ifndef ULFIUS_TOKEN_H
#define ULFIUS_TOKEN_H
#include <stddef.h>
#if defined(__GNUC__)
#pragma GCC visibility push(hidden)
#endif
/**
 * @brief Count fields separated by a nonempty delimiter, including empty fields. If
 *        requested, allocate a NULL-terminated array. Return zero on failure.
 */
size_t u_split_string(const char *value, const char *separator, char ***output);
/** @brief Release a NULL-terminated array of allocated strings and the array itself. */
void u_free_string_array(char **values);
/** @brief Return 1 if a NULL-terminated array contains an exact match for needle. */
int u_string_array_has_value(const char **values, const char *needle);
/**
 * @brief Return 1 for an exact match after ignoring surrounding whitespace on each string
 *        and on needle.
 */
int u_string_array_has_trimmed_value(const char **values, const char *needle);
/** @brief Trim byte from both ends in place and return a pointer into value. */
char *u_trimcharacter(char *value, char byte);
/** @brief Trim surrounding whitespace in place and return a pointer into value. */
const char *u_trimwhitespace(char *value);
#if defined(__GNUC__)
#pragma GCC visibility pop
#endif
#endif
