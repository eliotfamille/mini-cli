#include <stdio.h>
#include <stdlib.h>
#include "fonction.h"

int main(int argc, char *argv[])
{
    int chois;
    folder *root = malloc(sizeof(folder));
    root->name = "root"; root->parent = NULL;
    root->subFolders = NULL; root->nb_subFoders = 0;
    root->files = NULL; root->nbFiles = 0;

    mkdir(root, "docs");
    mkdir(root, "images");
    mkdir(root, "docs");
    list(root);
    do{
        printf("[0]: exit\t[1]: creat directory\t[2]: creat ");
        switch(chois){
            case 0:
                puts("Exit");
                return false;
                break;
            default :
                puts("Invalide chois");
                break;
        }
    }while(true);
    return 0;
}
