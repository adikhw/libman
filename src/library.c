#include "library.h"

#include <stdio.h>
#include <stdlib.h>

void library_init(Library *lib) {
  for (int n = 0; n < SHELF_COUNT; n++) {
    shelf_init(&lib->shelves[n]);
  }
  lib->next_id = 1;
}

int library_add(Library *lib, int shelf_no, const char *title,
                const char *author, const char *genre) {
  if (shelf_no < 1 || shelf_no > SHELF_COUNT) {
    return -1;
  }

  int id = lib->next_id;
  if (shelf_add(&lib->shelves[shelf_no - 1], id, title, author, genre) != 0) {
    return -1;
  }
  lib->next_id++;
  return id;
}

int library_add_with_id(Library *lib, int shelf_no, int id, const char *title,
                        const char *author, const char *genre) {
  if (shelf_no < 1 || shelf_no > SHELF_COUNT) {
    return -1;
  }

  if (shelf_add(&lib->shelves[shelf_no - 1], id, title, author, genre) != 0) {
    return -1;
  }
  if (id >= lib->next_id) {
    lib->next_id = id + 1;
  }
  return 0;
}

int library_remove(Library *lib, int id) {
  for (int n = 0; n < SHELF_COUNT; n++) {
    if (shelf_remove(&lib->shelves[n], id) == 0) {
      return 0;
    }
  }
  return -1;
}

Book *library_find_by_id(const Library *lib, int id, int *out_shelf_no) {
  for (int n = 0; n < SHELF_COUNT; n++) {
    Book *book = shelf_find_by_id(&lib->shelves[n], id);
    if (book != NULL) {
      if (out_shelf_no != NULL) {
        *out_shelf_no = n + 1;
      }
      return book;
    }
  }
  return NULL;
}

void library_search_title(const Library *lib, const char *keyword) {
  size_t total = 0;
  for (int n = 0; n < SHELF_COUNT; n++) {
    size_t count = 0;
    Book **result =
        shelf_search_title(&lib->shelves[n], keyword, &count);
    if (result != NULL) {
      printf("Lemari %d:\n", n + 1);
      for (size_t i = 0; i < count; i++) {
        book_print(result[i]);
      }
      free(result);
      total += count;
    }
  }
  if (total == 0) {
    printf("Tidak ditemukan\n");
  }
}

void library_search_genre(const Library *lib, const char *genre) {
  size_t total = 0;
  for (int n = 0; n < SHELF_COUNT; n++) {
    size_t count = 0;
    Book **result = shelf_search_genre(&lib->shelves[n], genre, &count);
    if (result != NULL) {
      printf("Lemari %d:\n", n + 1);
      for (size_t i = 0; i < count; i++) {
        book_print(result[i]);
      }
      free(result);
      total += count;
    }
  }
  if (total == 0) {
    printf("Tidak ditemukan\n");
  }
}

void library_print(const Library *lib) {
  for (int n = 0; n < SHELF_COUNT; n++) {
    printf("=== Lemari %d ===\n", n + 1);
    shelf_print(&lib->shelves[n]);
  }
}

void library_free(Library *lib) {
  for (int n = 0; n < SHELF_COUNT; n++) {
    shelf_free(&lib->shelves[n]);
  }
}
