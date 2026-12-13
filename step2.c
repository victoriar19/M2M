#include <stdio.h>
#include <stdint.h>

#define BUFFER 16
#define TAILLE_MEMOIRE 512

typedef struct {
  int16_t memoire[TAILLE_MEMOIRE];
} M2M;

// Ouverture du fichier en lecture :
FILE * ouvrir_fichier(char * nom){
  FILE * fichier_binaire = fopen(nom, "r");
  if (fichier_binaire == NULL){
    printf("Erreur");
  }
  return fichier_binaire;
}

// Lecture du fichier et affichage en hexa :
void lire_fichier(FILE * fichier_binaire){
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
}

int main() {
  FILE * fichier_binaire = ouvrir_fichier("addition.bin");
  if (fichier_binaire == NULL){
    return 1;
  }  
  lire_fichier(fichier_binaire);
  fclose(fichier_binaire);
  return 0;
}

