#include <stdio.h>

#define BUFFER 16

int main() {
  FILE * fichier_binaire;
// Ouverture du fichier en lecture :
  fichier_binaire = fopen("test_lignes.bin", "r");
  if (fichier_binaire == NULL){
    printf("Erreur");
    return 1;
  }

// Lecture du fichier : 
  int c = fgetc(fichier_binaire); 
  int compteur = 0;
  while(c != EOF){ //c avance de caractères en caractères jusqu'à la fin du fichier
    printf("%02X", c);
    compteur++;
    if (compteur % BUFFER == 0){ // on saute de ligne de 16 en 16
      printf("\n");
    }
    c = fgetc(fichier_binaire);
  }
  fclose(fichier_binaire);
  return 0;
}
