/* private string helpers
 * SPDX-License-Identifier: LGPL-2.1-only */
#ifndef ULFIUS_STRING_H
#define ULFIUS_STRING_H

#include <stddef.h>
#include <stdarg.h>

#if defined(__GNUC__)
#pragma GCC visibility push(hidden)
#define U_STRING_FORMAT(a, b) __attribute__((format(printf, a, b)))
#else
#define U_STRING_FORMAT(a, b)
#endif

/** @brief Return the byte length of value, or zero for NULL. */
size_t u_strlen(const char *value);
/** @brief Return nonzero if value is NULL or empty. */
int u_strnullempty(const char *value);
/** @brief Compare two strings lexically, sorting NULL after any string. */
int u_strcmp(const char *left, const char *right);
/** @brief Compare up to count bytes, sorting NULL after any string when count is nonzero. */
int u_strncmp(const char *left, const char *right, size_t count);
/** @brief Compare strings ignoring case, sorting NULL after any string. */
int u_strcasecmp(const char *left, const char *right);
/** @brief Copy a terminated string into dest, or return NULL for a NULL argument. */
char *u_strcpy(char *dest, const char *source);
/** @brief Copy up to count bytes with strncpy semantics, or return NULL for a NULL argument. */
char *u_strncpy(char *dest, const char *source, size_t count);
/** @brief Locate the first occurrence of byte, or return NULL. */
const char *u_strchr(const char *value, int byte);
/** @brief Locate the first occurrence of needle, or return NULL. */
const char *u_strstr(const char *value, const char *needle);
/** @brief Locate the first case-insensitive occurrence of needle, or return NULL. */
const char *u_strcasestr(const char *value, const char *needle);
/** @brief Locate needle within the first length bytes of value, or return NULL. */
const char *u_strnstr(const char *value, const char *needle, size_t length);
/** @brief Allocate a copy of source for the caller to release with u_free. */
char *u_strdup(const char *source);
/**
 * @brief Copy exactly length readable bytes, including embedded NULs, and append a
 *        terminator. Release with u_free.
 */
char *u_strndup(const char *source, size_t length);
/** @brief Allocate a formatted string from a va_list for the caller to release with u_free. */
char *u_vprintf(const char *format, va_list arguments);
/** @brief Allocate a formatted string for the caller to release with u_free. */
char *u_printf(const char *format, ...) U_STRING_FORMAT(1, 2);
/**
 * @brief Append formatted text and return an allocated result. Consume source even on
 *        failure, after formatting arguments that may alias it.
 */
char *u_appendf(char *source, const char *format, ...) U_STRING_FORMAT(2, 3);
/**
 * @brief Allocate a string with every non-overlapping occurrence of needle replaced.
 *        Release with u_free.
 */
char *u_replace(const char *source, const char *needle, const char *replacement);

#if defined(__GNUC__)
#pragma GCC visibility pop
#endif
#endif
