# Library Inventory (C)

Sistem inventaris perpustakaan kecil dengan 4 lemari buku. Dibuat dalam C
untuk latihan manajemen memori manual: `malloc`, `realloc`, `free`, dan
ownership.

## Fitur

- Tambah buku ke lemari 1-4 dengan id otomatis
- Tampilkan semua buku per lemari
- Hapus buku berdasarkan id
- Cari buku berdasarkan id, judul, atau genre
- Simpan dan muat data dari `library.csv`

## Build dan jalankan

Butuh `gcc` dan `make`.

```sh
make run
```

Build memakai AddressSanitizer dan UndefinedBehaviorSanitizer, jadi bug memori
langsung dilaporkan.

## Tes

```sh
make test
```

Tes memakai `assert`, mencakup tambah, cari, hapus, dan pencarian judul/genre.

## Struktur

```text
src/
  main.c      menu dan input
  book.*      struct Book dan operasinya
  shelf.*     satu lemari (array dinamis Book)
  library.*   empat lemari dan id global
  storage.*   simpan/muat CSV
tests/
  test_shelf.c
```

## Format CSV

```text
shelf,id,title,author,genre
1,1,Dune,Frank Herbert,SciFi
```

Field tidak boleh mengandung koma.

## Catatan memori

- `Book` memiliki `title`, `author`, `genre`; `book_free` membebaskannya.
- `Shelf` memiliki array `Book`; `shelf_free` membebaskan semuanya.
- `Library` memiliki 4 `Shelf`; `library_free` memanggil `shelf_free` per lemari.
- Hasil pencarian mengembalikan array pointer baru; pemanggil hanya membebaskan
  array-nya, bukan bukunya.
