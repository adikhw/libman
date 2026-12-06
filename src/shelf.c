#include "shelf.h"
#include <stdlib.h>

void shelf_init(Shelf *s) {

  s->books = NULL;
  s->count = 0;
  s->capacity = 0;
}

int shelf_add(Shelf *s, int id, const char *title, const char *author,
              const char *genre) {

  if (s->count == s->capacity) {
    size_t new_capacity;
    if (s->capacity == 0) {
      new_capacity = 4;
    } else {
      new_capacity = s->capacity * 2;
    }

    Book *tmp = realloc(s->books, new_capacity * sizeof(Book));
    if (tmp == NULL) {
      return 1;
    }
    s->books = tmp;
    s->capacity = new_capacity;
    if (book_init(&s->books[s->count], id, title, author, genre) != 0) {
      return -1;
    }
    s->count++;
  }
  return 0;
}
