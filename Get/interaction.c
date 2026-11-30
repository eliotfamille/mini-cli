#include "interaction.h"
#include "data.h"
#include <string.h>

// complete_txt
text *complete_txt(char *name)
{
    text *txt = malloc(sizeof(text));
    if (txt == NULL) {
        puts("Allocation failed");
        return NULL;
    }
    txt->name_text = strdup(name);
    txt->content_text = malloc(256);
    if (txt->content_text == NULL) {
        puts("Allocation failed");
        free(txt->name_text);
        free(txt);
        return NULL;
    }
    puts(name);
    puts("\tContent:");
    if (fgets(txt->content_text, 256, stdin) == NULL)
        txt->content_text[0] = '\0';
    return txt;
}
// complete_folder
folder * complete_folder(folder *hote, char *name)
{
    folder *fold=malloc(1*sizeof(folder));
    if(fold==NULL){
        puts("Faild allocation");
        return NULL;
    }
    fold->name=strdup(name);
    if(fold->name == NULL){
        free(fold);
        return NULL;
    }
    fold->parent=hote;
    fold->subFolders = NULL;
    fold->nb_subFoders = 0;
    fold->files = NULL;
    fold->nbFiles = 0;

    return fold;
}
