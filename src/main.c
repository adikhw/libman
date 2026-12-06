#include "library.h"
#include "storage.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DATA_PATH "library.csv"

static int read_line(char *buffer, size_t size) {
  if (fgets(buffer, (int)size, stdin) == NULL) {
    return -1;
  }
  buffer[strcspn(buffer, "\n")] = '\0';
  return 0;
}

static int read_int(void) {
  char buffer[100];
  if (read_line(buffer, sizeof(buffer)) != 0) {
    return -1;
  }

  char *end;
  long value = strtol(buffer, &end, 10);
  if (end == buffer) {
    return -1;
  }
  return (int)value;
}

static int is_valid_field(const char *text) {
  if (text == NULL || text[0] == '\0') {
    return 0;
  }
  if (strchr(text, ',') != NULL) {
    return 0;
  }
  return 1;
}

static void handle_add(Library *lib) {
  char title[100];
  char author[100];
  char genre[100];

  printf("Shelf number (1-%d): ", SHELF_COUNT);
  int shelf_no = read_int();

  printf("Title: ");
  if (read_line(title, sizeof(title)) != 0) {
    return;
  }
  printf("Author: ");
  if (read_line(author, sizeof(author)) != 0) {
    return;
  }
  printf("Genre: ");
  if (read_line(genre, sizeof(genre)) != 0) {
    return;
  }

  if (!is_valid_field(title) || !is_valid_field(author) ||
      !is_valid_field(genre)) {
    printf("Field tidak boleh kosong atau mengandung koma\n");
    return;
  }

  int id = library_add(lib, shelf_no, title, author, genre);
  if (id == -1) {
    printf("Gagal menambah buku\n");
  } else {
    printf("Buku ditambahkan dengan id %d\n", id);
  }
}

static void handle_list(const Library *lib) { library_print(lib); }

static void handle_remove(Library *lib) {
  printf("Id: ");
  int id = read_int();
  if (library_remove(lib, id) == 0) {
    printf("Buku dihapus\n");
  } else {
    printf("Id tidak ditemukan\n");
  }
}

static void handle_search(const Library *lib) {
  printf("1 Cari id\n2 Cari nama\n3 Cari genre\nPilihan: ");
  int choice = read_int();

  if (choice == 1) {
    printf("Id: ");
    int id = read_int();
    Book *book = library_find_by_id(lib, id, NULL);
    if (book != NULL) {
      book_print(book);
    } else {
      printf("Tidak ditemukan\n");
    }
  } else if (choice == 2 || choice == 3) {
    char keyword[100];
    printf("Keyword: ");
    if (read_line(keyword, sizeof(keyword)) != 0) {
      return;
    }
    if (choice == 2) {
      library_search_title(lib, keyword);
    } else {
      library_search_genre(lib, keyword);
    }
  } else {
    printf("Pilihan tidak valid\n");
  }
}

int main(void) {
  Library lib;
  library_init(&lib);
  if (storage_load(&lib, DATA_PATH) != 0) {
    printf("Peringatan: gagal memuat %s\n", DATA_PATH);
  }

  int running = 1;
  while (running) {
    printf("\n1 Tambah\n2 Tampilkan\n3 Hapus\n4 Cari\n0 Keluar\nPilihan: ");
    int choice = read_int();
    if (feof(stdin)) {
      break;
    }

    switch (choice) {
    case 1:
      handle_add(&lib);
      break;
    case 2:
      handle_list(&lib);
      break;
    case 3:
      handle_remove(&lib);
      break;
    case 4:
      handle_search(&lib);
      break;
    case 0:
      running = 0;
      break;
    default:
      printf("Pilihan tidak valid\n");
      break;
    }
  }

  if (storage_save(&lib, DATA_PATH) != 0) {
    printf("Peringatan: gagal menyimpan %s\n", DATA_PATH);
  }

  library_free(&lib);
  return 0;
}
