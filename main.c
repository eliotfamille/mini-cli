#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "data.h"
#include "fonction.h"
#include "interaction.h"

int main(int argc, char *argv[])
{
    folder *root = complete_folder(NULL, "root");
    folder *hote = root;

    char *input = malloc(256);
    if(input==NULL){
        puts("faild allocation I");
        return 1;
    }

    do{
        pwd(hote);
        printf(" >");
        if (fgets(input, 256, stdin) == NULL){
            puts("faild enter");
            break;
        }else {
            input[strcspn(input, "\n")] = '\0';
            char *cmd = strtok(input, " "); // to stock the cmd

            if(cmd==NULL){
                continue;
            }
            else if (strcmp(cmd, "ls")==0) {
                list(hote);
            }
            else if(strcmp(cmd, "cd")==0){
                char *arg = strtok(NULL, " ");
                if (arg == NULL)
                    hote = root;
                folder *dest = cd(hote, arg);
                if (dest != NULL)
                    hote = dest;
                else{
                    puts("folder not found.");
                }
                Free(dest);
            }
            else if (strcmp(cmd, "search")==0) {
                char *arg = strtok(NULL, " ");
                if (arg == NULL)
                    puts("Missing name");
                else{
                    search(hote, arg);
                }
            }
            else if(strcmp(cmd, "mkdir")==0 ){
                char *arg = strtok(NULL, " ");
                if (arg == NULL)
                    puts("missing name");
                while(arg != NULL){ // multipl arg
                    mkdir(hote, arg);
                    arg = strtok(NULL, " ");
                }
            }
            else if(strcmp(cmd, "touch")==0){
                char *arg = strtok(NULL, " ");
                while (arg != NULL){
                    touch(hote, arg);
                    arg = strtok(NULL, " ");
                }
            }
            else if (strcmp(cmd, "exit")==0) {
                puts("Clean memorie");
                Free(root);
                break;
            }
            else{
                puts("commande not find.");
            }
        }
        printf("files %d\t folders %d\n",hote->nbFiles,hote->nb_subFoders);
    }while(true);
    Free(root);
    free(input);
    return 0;
}
