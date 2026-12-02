/* private websocket extension collection
 * SPDX-License-Identifier: LGPL-2.1-only */
#ifndef ULFIUS_LIST_H
#define ULFIUS_LIST_H
#include <stddef.h>

#ifndef ULFIUS_POINTER_LIST_TYPE
#define ULFIUS_POINTER_LIST_TYPE
typedef struct _u_pointer_list u_pointer_list_t;
#endif
struct _u_pointer_list {
        size_t  size;
        void  **list;
};

#if defined(__GNUC__)
#pragma GCC visibility push(hidden)
#endif
/** @brief Initialize an empty pointer list. */
void u_pointer_list_init(u_pointer_list_t *list);
/** @brief Return the number of items, or zero for a NULL list. */
size_t u_pointer_list_size(const u_pointer_list_t *list);
/** @brief Return the stored pointer at index, or NULL if the index is out of range. */
void *u_pointer_list_get_at(const u_pointer_list_t *list, size_t index);
/** @brief Append an item and return 1 on success. On failure the list retains its contents. */
int u_pointer_list_append(u_pointer_list_t *list, void *item);
/** @brief Call destroy on each item if supplied, then free the backing array and empty the list. */
void u_pointer_list_clean_free(u_pointer_list_t *list, void (*destroy)(void *));
#if defined(__GNUC__)
#pragma GCC visibility pop
#endif
#endif
