#ifndef DATA_H
#define DATA_H
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

// text files
typedef struct text{
    char *name_text;
    char *content_text;
}text;

typedef struct folder{
    char *name;
    struct folder *parent;
    struct folder **subFolders;
    int nb_subFoders;
    text **files;
    int nbFiles;
}folder;

#endif
