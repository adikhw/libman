#ifndef BOOK_H
#define BOOK_H

typedef struct {

  int id;
  char *title;
  char *author;
  char *genre;

} Book;

int book_init(Book *b, int id, const char *title, const char *author,
              const char *genre);
void book_free(Book *b);
void book_print(const Book *b);

#endif
