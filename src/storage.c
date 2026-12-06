#define _GNU_SOURCE
#include "storage.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int storage_save(const Library *lib, const char *path) {
  FILE *fp = fopen(path, "w");
  if (fp == NULL) {
    return -1;
  }

  fprintf(fp, "shelf,id,title,author,genre\n");
  for (int n = 0; n < SHELF_COUNT; n++) {
    const Shelf *s = &lib->shelves[n];
    for (size_t i = 0; i < s->count; i++) {
      const Book *b = &s->books[i];
      fprintf(fp, "%d,%d,%s,%s,%s\n", n + 1, b->id, b->title, b->author,
              b->genre);
    }
  }

  fclose(fp);
  return 0;
}

static int parse_int(const char *text, long *out) {
  char *end;
  long value = strtol(text, &end, 10);
  if (end == text) {
    return -1;
  }
  *out = value;
  return 0;
}

int storage_load(Library *lib, const char *path) {
  FILE *fp = fopen(path, "r");
  if (fp == NULL) {
    return 0;
  }

  char line[512];
  if (fgets(line, sizeof(line), fp) == NULL) {
    fclose(fp);
    return 0;
  }

  while (fgets(line, sizeof(line), fp) != NULL) {
    line[strcspn(line, "\n")] = '\0';

    char *cursor = line;
    char *shelf_str = strsep(&cursor, ",");
    char *id_str = strsep(&cursor, ",");
    char *title_str = strsep(&cursor, ",");
    char *author_str = strsep(&cursor, ",");
    char *genre_str = strsep(&cursor, ",");

    if (shelf_str == NULL || id_str == NULL || title_str == NULL ||
        author_str == NULL || genre_str == NULL) {
      fprintf(stderr, "Peringatan: baris tidak lengkap, dilewati\n");
      continue;
    }

    long shelf_no;
    long id;
    if (parse_int(shelf_str, &shelf_no) != 0 || parse_int(id_str, &id) != 0) {
      fprintf(stderr, "Peringatan: angka tidak valid, dilewati\n");
      continue;
    }

    if (id <= 0 || library_find_by_id(lib, (int)id, NULL) != NULL) {
      fprintf(stderr, "Peringatan: id %ld rusak atau duplikat, dilewati\n",
              id);
      continue;
    }

    if (library_add_with_id(lib, (int)shelf_no, (int)id, title_str, author_str,
                            genre_str) != 0) {
      fprintf(stderr, "Peringatan: gagal menambah baris, dilewati\n");
      continue;
    }
  }

  fclose(fp);
  return 0;
}
