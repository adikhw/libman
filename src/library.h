#ifndef LIBRARY_H
#define LIBRARY_H

#include "shelf.h"

#define SHELF_COUNT 4

typedef struct {
  Shelf shelves[SHELF_COUNT];
  int next_id;
} Library;

void library_init(Library *lib);
int library_add(Library *lib, int shelf_no, const char *title,
                const char *author, const char *genre);
int library_add_with_id(Library *lib, int shelf_no, int id, const char *title,
                        const char *author, const char *genre);
int library_remove(Library *lib, int id);
Book *library_find_by_id(const Library *lib, int id, int *out_shelf_no);
void library_search_title(const Library *lib, const char *keyword);
void library_search_genre(const Library *lib, const char *genre);
void library_print(const Library *lib);
void library_free(Library *lib);

#endif
