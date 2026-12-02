#ifndef FONCTION_H
#define FONCTION_H

#include "data.h"
#include "interaction.h"


// verification
folder *find_folder(folder *hote, char *to_find);
text *find_text(folder *hote, char *name);

// show
void list(folder *hote);

// command
folder *cd(folder *hote, char *name);
void search(folder *hote,char *name);
void touch(folder *hote,char *name);
void mkdir(folder *hote,char *name);
void pwd(folder *hote);

#endif
