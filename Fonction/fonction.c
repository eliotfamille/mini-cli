#include "fonction.h"
#include "data.h"

folder *root=NULL;
int i_pwd=0;
int i_pwd_find=0;
char **pwd=NULL;
char **pwd_find=NULL;

// if a foldere is in the directory
folder *find_folder(folder* hote, char *to_find)
{
    for(int i=0; i<hote->nb_subFoders; i++){
        if (strcmp(hote->subFolders[i]->name, to_find) == 0)
            return hote->subFolders[i];
    }
    return NULL;
}
// if a file is in the directory
text *find_text(folder* hote, char *name)
{
    if(hote->nbFiles>0){
        for(int i=0; i<hote->nbFiles; i++){
            if(&hote->files[i]->name_text == &name)
                return hote->files[i];
        }
    }
    return NULL;
}

// show content_folder
void list(folder* hote)
{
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
void cd(folder* hote, char *name)
{
    if(find_folder(hote,name)){
        i_pwd++;
        pwd=realloc(pwd,i_pwd*sizeof(char*));
        int i=0;
        while(&hote->subFolders[i]->name!=&name){i++;}
        pwd[i_pwd]=name;
        root=hote->subFolders[i];
    }
    else{
        puts("Files not found");
        return;
    }
}

// search
void search(folder *hote, char *name)
{
    i_pwd_find++;
    pwd_find=realloc(pwd_find,i_pwd_find*sizeof(char*));
    pwd_find[sizeof(pwd_find)-1]=name;

    if(hote==NULL){
        i_pwd_find--;
        pwd_find=realloc(pwd_find,i_pwd_find*sizeof(char*));
        return;
    }
    if(&hote->name==&name){
        for(int i=0; i<sizeof(pwd_find);i++){
            printf("%s/",pwd_find[i]);
        }
        free(pwd_find);
        i_pwd_find=0;
        return;
    }
    if(find_folder(hote,name)){
        for(int i=0; i<sizeof(pwd_find);i++){
            printf("%s/",pwd_find[i]);
        }
        printf("%s.txt",name);
        free(pwd_find);
        i_pwd_find=0;
        return;
    }
    for(int i=0;i<hote->nb_subFoders;i++){
        search(hote->subFolders[i],name);
    }
    free(pwd_find);
    i_pwd_find=0;
}

// creat_text
void touch(folder* hote, text *file)
{
    if(find_text(hote,file->name_text)==NULL){
        puts("Alraidy exist");
        return;
    }
    hote->nbFiles++;
    hote->files=realloc(hote->files,hote->nbFiles*sizeof(text));
    if(hote->files==NULL){
        puts("Failde redemetion");
        hote->nbFiles--;
        return;
    }
    hote->files[hote->nbFiles -1]=file;
}
// creat_directory
void mkdir(folder *hote, char *name)
{
    if (find_folder(hote, name) != NULL) {
        puts("Directory already exists");
        return;
    }

    folder *fold = malloc(sizeof(folder));
    if (fold == NULL) {
        puts("Allocation failed");
        return;
    }
    fold->name = strdup(name);
    fold->parent = hote;
    fold->subFolders = NULL;
    fold->nb_subFoders = 0;
    fold->files = NULL;
    fold->nbFiles = 0;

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
