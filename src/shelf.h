#ifndef SHELF_H
#define SHELF_H

#include "book.h"
#include <stddef.h>

typedef struct {
  Book *books;
  size_t count;
  size_t capacity;
} Shelf;

void shelf_init(Shelf *s);
int shelf_add(Shelf *s, int id, const char *title, const char *author,
              const char *genre);
int shelf_remove(Shelf *s, int id);
Book *shelf_find_by_id(const Shelf *s, int id);
Book **shelf_search_title(const Shelf *s, const char *keyword,
                          size_t *out_count);
Book **shelf_search_genre(const Shelf *s, const char *genre, size_t *out_count);
void shelf_print(const Shelf *s);
void shelf_free(Shelf *s);

#endif
