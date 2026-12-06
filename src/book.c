#include "book.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int book_init(Book *b, int id, const char *title, const char *author,
              const char *genre) {
  b->id = id;
  b->title = strdup(title);
  b->author = strdup(author);
  b->genre = strdup(genre);

  if (b->title == NULL || b->author == NULL || b->genre == NULL) {
    free(b->title);
    free(b->author);
    free(b->genre);

    return -1;
  }
  return 0;
}

void book_free(Book *b) {
  free(b->title);
  b->title = NULL;
  free(b->author);
  b->author = NULL;
  free(b->genre);
  b->genre = NULL;
}

void book_print(const Book *b) {
  printf("id: %d, title: %s, author: %s, genre: %s\n", b->id, b->title,
         b->author, b->genre);
}
