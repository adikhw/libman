#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "shelf.h"

static void test_add_grows_array(void) {
  Shelf s;
  shelf_init(&s);

  for (int i = 1; i <= 10; i++) {
    int rc = shelf_add(&s, i, "Title", "Author", "Fantasy");
    assert(rc == 0);
  }

  assert(s.count == 10);
  assert(s.capacity >= 10);

  shelf_free(&s);
}

static void test_find_by_id(void) {
  Shelf s;
  shelf_init(&s);
  shelf_add(&s, 1, "Dune", "Frank Herbert", "SciFi");
  shelf_add(&s, 2, "Emma", "Jane Austen", "Romance");

  Book *found = shelf_find_by_id(&s, 2);
  assert(found != NULL);
  assert(strcmp(found->title, "Emma") == 0);

  assert(shelf_find_by_id(&s, 99) == NULL);

  shelf_free(&s);
}

static void test_remove_middle_keeps_order(void) {
  Shelf s;
  shelf_init(&s);
  shelf_add(&s, 1, "A", "Author", "G");
  shelf_add(&s, 2, "B", "Author", "G");
  shelf_add(&s, 3, "C", "Author", "G");

  int rc = shelf_remove(&s, 2);
  assert(rc == 0);
  assert(s.count == 2);
  assert(s.books[0].id == 1);
  assert(s.books[1].id == 3);
  assert(shelf_find_by_id(&s, 2) == NULL);

  // removing the same id again must fail cleanly
  rc = shelf_remove(&s, 2);
  assert(rc == -1);
  assert(s.count == 2);

  shelf_free(&s);
}

static void test_search_title_ignores_case(void) {
  Shelf s;
  shelf_init(&s);
  shelf_add(&s, 1, "The Hobbit", "Tolkien", "Fantasy");
  shelf_add(&s, 2, "Dune", "Frank Herbert", "SciFi");

  size_t n = 0;
  Book **result = shelf_search_title(&s, "hobbit", &n);
  assert(result != NULL);
  assert(n == 1);
  assert(result[0]->id == 1);
  free(result); // free the array only, the books belong to the shelf

  result = shelf_search_title(&s, "zzz", &n);
  assert(result == NULL);
  assert(n == 0);

  shelf_free(&s);
}

static void test_search_genre_exact_match(void) {
  Shelf s;
  shelf_init(&s);
  shelf_add(&s, 1, "A", "X", "Fantasy");
  shelf_add(&s, 2, "B", "X", "SciFi");
  shelf_add(&s, 3, "C", "X", "fantasy");

  size_t n = 0;
  Book **result = shelf_search_genre(&s, "FANTASY", &n);
  assert(result != NULL);
  assert(n == 2);
  free(result);

  result = shelf_search_genre(&s, "Fant", &n); // partial text must NOT match
  assert(result == NULL);

  shelf_free(&s);
}

int main(void) {
  test_add_grows_array();
  test_find_by_id();
  test_remove_middle_keeps_order();
  test_search_title_ignores_case();
  test_search_genre_exact_match();
  printf("All tests passed\n");
  return 0;
}
