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
void shelf_print(const Shelf *s);
void shelf_free(Shelf *s);

#endif
