#include "shelf.h"
#include <stdio.h>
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
      return -1;
    }
    s->books = tmp;
    s->capacity = new_capacity;
  }
  if (book_init(&s->books[s->count], id, title, author, genre) != 0) {
    return -1;
  }
  s->count++;
  return 0;
}

void shelf_print(const Shelf *s) {
  if (s->count == 0) {
    printf("Lemari kosong\n");
    return;
  }
  for (size_t i = 0; i < s->count; i++) {
    book_print(&s->books[i]);
  }
}

void shelf_free(Shelf *s) {
  for (size_t i = 0; i < s->count; i++) {
    book_free(&s->books[i]);
  }
  free(s->books);
  s->books = NULL;
  s->count = 0;
  s->capacity = 0;
}
