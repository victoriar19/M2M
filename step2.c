#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include "step1.h"

#define BUFFER 16
#define TAILLE_MEMOIRE 512

typedef struct {
  int16_t memoire[TAILLE_MEMOIRE];
  int16_t IR;
  int16_t ACC;
  int16_t XR;
  int16_t SR;
  int16_t PC; // WARNING: PC est sur 9 bits !!!!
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
    compteur += 8;
    if (compteur % BUFFER == 0){ // on saute de ligne de 16 en 16
      printf("\n");
    }
    c = fgetc(fichier_binaire);
  }
}

// Lecture du fichier
void read_file (char * file_name){
  // int16_t memoire[512];
  FILE *f = fopen(file_name, "rb");
  if (f == NULL) {
      perror("fopen");
      printf("err file not found");
      exit(EXIT_FAILURE);
      // raise_error("err fichier non trouver");
  }

  uint16_t mot;
  // int i = 0;
  while (fread(&mot, sizeof mot, 1, f) == 1) {
    printf("0x%04X\n", (unsigned)mot);
    // memoire[i] = mot;
    Binaire_Instr * instruction = read_binaire_instr(mot);
    print_str_binaire(instruction);
    // i ++;
      /* ensuite : read_binaire_instr((int16_t)mot); */
  }

  fclose(f);
  // return memoire;
}

int main() {
  FILE * fichier_binaire = ouvrir_fichier("binaires/addition_variable");
  if (fichier_binaire == NULL){
    return 1;
  }  
  lire_fichier(fichier_binaire);
  fclose(fichier_binaire);
  
  read_file("binaires/addition_variable");

  return 0;
  
}

