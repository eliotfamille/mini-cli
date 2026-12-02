#include "fonction.h"
#include "data.h"
#include "interaction.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// if a foldere is in the directory
folder *find_folder(folder* hote, char *to_find){
    for(int i=0; i<hote->nb_subFoders; i++){
        if (strcmp(hote->subFolders[i]->name, to_find) == 0)
            return hote->subFolders[i];
    }
    return NULL;
}
// if a file is in the directory
text *find_text(folder* hote, char *name){
    if(hote->nbFiles>0){
        for(int i=0; i<hote->nbFiles; i++){
            if(strcmp(hote->files[i]->name_text, name) == 0)
                return hote->files[i];
        }
    }
    return NULL;
}
// verifi if name is valide
int valid(char *name){
    if (strcmp(name, ".") == 0 || strcmp(name, "..") == 0 || strchr(name, '/') != NULL) {
        puts("Invalid name");
        return 0;
    }
    return 1;
}
// show content_folder
void list(folder* hote){
    if(hote->nb_subFoders>0){
        for(int i=0; i<hote->nb_subFoders; i++){
            printf("[%s]\n",hote->subFolders[i]->name);
        }
    }
    if(hote->nbFiles){
        for(int i=0; i<hote->nbFiles; i++){
            printf("%s.txt\n",hote->files[i]->name_text);
        }
    }
}
// access to an folder
folder *cd(folder* hote, char *name){
    if(strcmp(name, "..")==0)
        return hote->parent != NULL ? hote->parent : hote;
    if(find_folder(hote,name)!=NULL)
        return find_folder(hote, name);
    else
        return NULL;
}
// search
void search(folder *hote, char *name){
    if(strcmp(hote->name, name)==0){
        pwd(hote);
        printf("\n");
    }
    for(int i=0; i<hote->nbFiles;i++){
        if(strcmp(hote->files[i]->name_text, name)==0){
            pwd(hote);
            printf("%s.txt\n",name);
        }
    }
    for(int i=0; i<hote->nb_subFoders;i++){
        search(hote->subFolders[i], name);
    }
}
// creat_text
void touch(folder* hote, char *name){
    if(!valid(name))
        return;
    if(find_text(hote,name)!=NULL){
        puts("Alraidy exist");
        return;
    }

    text *temp = complete_txt(name);
    if (temp!=NULL){
        hote->nbFiles++;
        hote->files=realloc(hote->files,hote->nbFiles*sizeof(text*));
        if(hote->files==NULL){
            puts("Failde redemetion");
            hote->nbFiles--;
            return;
        }
        hote->files[hote->nbFiles-1]=temp;
    }
}
// creat_directory
void mkdir(folder *hote, char *name){
    if(!valid(name))
        return;
    if (find_folder(hote, name) != NULL) {
        puts("Directory already exists");
        return;
    }

    folder *fold = complete_folder(hote, name);
    if (fold == NULL) {
        puts("Allocation failed");
        return;
    }

    folder **tmp = realloc(hote->subFolders,
                           (hote->nb_subFoders + 1) * sizeof(folder *));
    if (tmp == NULL) {
        puts("Allocation failed");
        free(fold->name);
        free(fold);
        return;
    }
    hote->subFolders = tmp;
    hote->subFolders[hote->nb_subFoders] = fold;
    hote->nb_subFoders++;
}
// pwd
void pwd(folder *hote){
    if (hote == NULL)
        return;
    pwd(hote->parent);
    printf("%s/", hote->name);
}
// free memori
void Free(folder *hote){
    for(int i=0;i<hote->nb_subFoders; i++)
        Free(hote->subFolders[i]);
    free(hote->subFolders);
    // files
    for (int i=0; i<hote->nbFiles; i++) {
        free(hote->files[i]->name_text);
        free(hote->files[i]->content_text);
        free(hote->files[i]);
    }
    free(hote->files);

    free(hote->name);
    free(hote);
}
