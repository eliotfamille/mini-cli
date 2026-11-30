#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "fonction.h"
#include "interaction.h"

int main(int argc, char *argv[])
{
    folder *root = complete_folder(NULL, "root");

    char *input = malloc(256);
    if(input==NULL){
        puts("faild allocation I");
    }

    do{
        printf(">");
        if (fgets(input, 256, stdin) == NULL){
            puts("faild enter");
            break;
        }else {
            input[strcspn(input, "\n")] = '\0';
            char *cmd = strtok(input, " ");

            if (strcmp(cmd, "ls")==0) {
                list(root);
            }
            else if (strcmp(cmd, "exit")==0) {
                break;
            }
            else if(strcmp(cmd, "mkdir")==0 ){
                char *arg = strtok(NULL, " ");
                if (arg == NULL)
                    puts("missing name");
                while(arg != NULL){
                    mkdir(root, arg);
                    arg = strtok(NULL, " ");
                }
            }
            else{
                puts("commande not find.");
            }
        }
    }while(true);
    free(input);
    return 0;
}
