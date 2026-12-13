#include <stdio.h>
#include "step2.h"
#include "step1.h"
#include "assembleur.h"

int main(int argc, char *argv[]){
    if (argc != 3){
        printf("Il manque le nom des fichiers (assembleur et binaire)");
        return -1;
    }
    char * file_name_assembleur = argv[1];
    char * file_name_binaire = argv[2];
    assembleur(file_name_assembleur,file_name_binaire);
    simulateur(file_name_binaire);
}