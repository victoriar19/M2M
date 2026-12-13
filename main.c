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
    printf("\n\n----------------------------------------------------------");
    printf("\n----------------------- ASSEMBLEUR -----------------------");
    printf("\n----------------------------------------------------------\n");
 
    assembleur(file_name_assembleur,file_name_binaire);
    printf("\n\n----------------------------------------------------------");
    printf("\n----------------------- SIMULATEUR -----------------------");
    printf("\n----------------------------------------------------------\n");
    simulateur(file_name_binaire);
}
