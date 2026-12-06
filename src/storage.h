#ifndef STORAGE_H
#define STORAGE_H

#include "library.h"

int storage_save(const Library *lib, const char *path);
int storage_load(Library *lib, const char *path);

#endif
