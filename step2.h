#ifndef STEP2_H
#define STEP2_H

#include <stdbool.h>   
#include <stdint.h>
#include "step1.h"
//Les constantes :

#define BUFFER 16
#define TAILLE_MEMOIRE 512
#define MASQUE_PC 0x01FF
#define MASQUE_VALEUR_MEMOIRE 0x01FF
#define MASQUE_PC 0x01FF
#define FLAG_N 0x8000
#define FLAG_Z 0x4000

//Structure du processeur :

typedef struct {
  int16_t memoire[TAILLE_MEMOIRE];
  int16_t IR;
  int16_t ACC;
  int16_t XR;
  int16_t SR;
  int arret;
} M2M;

//Fonctions :


//Lecture du fichier en big-endian :
M2M * read_file (char * file_name);
// Affiche la mémmoire et les registres
void print_processeur(M2M * processeur);
//Affichage des différentes valeurs opérandes :
int valeur_operande(M2M * processeur, Binaire_Instr * instruction);
//Execution
void executer_etape(M2M * processeur);
void execute_instruction(M2M *processeur, Mnemonique mnemonique, int16_t value);
//Simulateur 
void simulateur(char * file_name);

// Chargement, stockage et calculs sur ACC
void execute_lda(M2M *processeur, int16_t valeur);
void execute_sta(M2M *processeur, int16_t adresse);
void execute_ada(M2M *processeur, int16_t valeur);
void execute_sba(M2M *processeur, int16_t valeur);

// Chargement, stockage et calculs sur XR
void execute_ldx(M2M *processeur, int16_t valeur);
void execute_stx(M2M *processeur, int16_t adresse);
void execute_adx(M2M *processeur, int16_t valeur);
void execute_sbx(M2M *processeur, int16_t valeur);

// Comparaisons
void execute_cpa(M2M *processeur, int16_t valeur);
void execute_cpx(M2M *processeur, int16_t valeur);

// Branchements
void execute_bri(M2M *processeur, int16_t adresse);
void execute_bzt(M2M *processeur, int16_t adresse);
void execute_bzf(M2M *processeur, int16_t adresse);
void execute_bnt(M2M *processeur, int16_t adresse);
void execute_bnf(M2M *processeur, int16_t adresse);

// Entrée, sortie, arrêt
void execute_inp(M2M *processeur);
void execute_out(M2M *processeur);
void execute_stp(M2M *processeur);


#endif
