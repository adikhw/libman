#define _GNU_SOURCE
#include "shelf.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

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

static int find_index(const Shelf *s, int id) {
  for (size_t i = 0; i < s->count; i++) {
    if (s->books[i].id == id) {
      return (int)i;
    }
  }
  return -1;
}

int shelf_remove(Shelf *s, int id) {
  int index = find_index(s, id);
  if (index == -1) {
    return -1;
  }
  book_free(&s->books[index]);
  memmove(&s->books[index], &s->books[index + 1],
          (s->count - (size_t)index - 1) * sizeof(Book));
  s->count--;
  return 0;
}

Book *shelf_find_by_id(const Shelf *s, int id) {
  int index = find_index(s, id);
  if (index == -1) {
    return NULL;
  }
  return (Book *)&s->books[index];
}

Book **shelf_search_title(const Shelf *s, const char *keyword,
                          size_t *out_count) {
  *out_count = 0;
  if (s->count == 0) {
    return NULL;
  }

  Book **result = malloc(s->count * sizeof(Book *));
  if (result == NULL) {
    return NULL;
  }

  for (size_t i = 0; i < s->count; i++) {
    if (strcasestr(s->books[i].title, keyword) != NULL) {
      result[*out_count] = (Book *)&s->books[i];
      (*out_count)++;
    }
  }

  if (*out_count == 0) {
    free(result);
    return NULL;
  }
  return result;
}

Book **shelf_search_genre(const Shelf *s, const char *genre,
                          size_t *out_count) {
  *out_count = 0;
  if (s->count == 0) {
    return NULL;
  }

  Book **result = malloc(s->count * sizeof(Book *));
  if (result == NULL) {
    return NULL;
  }

  for (size_t i = 0; i < s->count; i++) {
    if (strcasecmp(s->books[i].genre, genre) == 0) {
      result[*out_count] = (Book *)&s->books[i];
      (*out_count)++;
    }
  }

  if (*out_count == 0) {
    free(result);
    return NULL;
  }
  return result;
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
