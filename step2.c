#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include "step1.h"

#define BUFFER 16
#define TAILLE_MEMOIRE 512
#define MASQUE_PC 0x01FF
#define MASQUE_VALEUR_MEMOIRE 0x01FF
#define MASQUE_PC 0x01FF
#define FLAG_N 0x8000
#define FLAG_Z 0x4000

const char * separateur_str = "----------------------";
int nb_instruction = 0;

typedef struct {
  int16_t memoire[TAILLE_MEMOIRE];
  int16_t IR;
  int16_t ACC;
  int16_t XR;
  int16_t SR;
  int arret;
} M2M;



//Lecture du fichier en big-endian :
M2M * read_file (char * file_name);
//
void print_processeur(M2M * processeur);
//
//Affichage des différentes valeurs opérandes :
int valeur_operande(M2M * processeur, Binaire_Instr * instruction);
//
void executer_etape(M2M * processeur);
void execute_instruction(M2M *processeur, Mnemonique mnemonique, int16_t value);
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





// Lecture du fichier en big-endian
M2M * read_file (char * file_name){
  M2M * processeur = malloc(sizeof(M2M));
  processeur->IR = 0;
  processeur->ACC = 0;
  processeur->XR = 0;
  processeur->SR = 0;
  

  FILE *f = fopen(file_name, "rb");
  if (f == NULL) {
      perror("fopen");
      printf("err file not found");
      exit(EXIT_FAILURE);
      // raise_error("err fichier non trouver");
  }

  uint8_t octets[2];
  int i = 0;
  while (fread(octets, 1, 2, f) == 2) {
    uint16_t mot = (uint16_t)((octets[0] << 8) | octets[1]);  // big-endian
    printf("0x%04X\n", (unsigned)mot);
    processeur->memoire[i] = mot;
    nb_instruction ++;
    Binaire_Instr * instruction = read_binaire_instr(mot);
    print_str_binaire(instruction);
    i ++;
  }

  fclose(f);
  return processeur;
}

void print_processeur(M2M * processeur){
  // Affiche la memoire
  printf("%s Instruction %s\n",separateur_str,separateur_str);
  for (int i = 0; i < nb_instruction; i++){
    printf("0x%04X\n", (int16_t)processeur->memoire[i]);
  }
  
  // Affiche les états des registres
  printf("%s Registre %s\n", separateur_str,separateur_str);
  printf("IR = %d\n",processeur->IR);
  printf("ACC = %d \n",processeur->ACC);
  printf("XR = %d \n",processeur->XR);
  printf("SR = %d \n",processeur->SR);
}


int valeur_operande(M2M * processeur, Binaire_Instr * instruction){
  int16_t valeur = 0;
  // Pour les valeurs Immédiates :
  if (instruction->mode == OPD_AUCUN){
    valeur = instruction->valeur;
  }
  // Pour les valeurs Directes :
  else if (instruction->mode == OPD_DIRECT){
    valeur = processeur->memoire[instruction->valeur];
  }
  //Pour les valeurs Indirectes :
  else if (instruction->mode == OPD_INDIRECT){
    int16_t adresse = processeur->memoire[instruction->valeur];
    valeur = processeur->memoire[adresse];
  }
  //Pour les valeurs Indexés :
  else if (instruction->mode == OPD_INDEXE){
    int16_t adresse = instruction-> valeur + processeur->XR;
    valeur = processeur->memoire[adresse];
  }
  return valeur;
}

void executer_etape(M2M * processeur){
  //Copier le mot lu à l’adresse pointée par PC dans IR
  processeur->IR=processeur->memoire[((processeur->SR) & MASQUE_PC)/16];
  //Décoder l'instruction
  Binaire_Instr * instruction = read_binaire_instr(processeur->IR);
  //Incrémenter le PC
  processeur->SR = processeur->SR+16;
  // Résoudre la valeur effective de l'opérande : 
  int16_t valeur = valeur_operande(processeur, instruction);
  //printf("valeur = %d\n", valeur);
  //Exécution de l'instruction
  execute_instruction(processeur,(Mnemonique) instruction->mnemonique, valeur);
}


void execute_instruction(M2M *processeur, Mnemonique mnemonique, int16_t value){
  switch (mnemonique) {
    case LDA: execute_lda(processeur, value); break;
    case STA: execute_sta(processeur, value); break;
    case ADA: execute_ada(processeur, value); break;
    case SBA: execute_sba(processeur, value); break;
    
    case LDX: execute_ldx(processeur, value); break;
    case STX: execute_stx(processeur, value); break;
    case ADX: execute_adx(processeur, value); break;
    case SBX: execute_sbx(processeur, value); break;
    
    case CPA: execute_cpa(processeur, value); break;
    case CPX: execute_cpx(processeur, value); break;

    case BRI: execute_bri(processeur, value); break;
    case BZT: execute_bzt(processeur, value); break;
    case BZF: execute_bzf(processeur, value); break;
    case BNT: execute_bnt(processeur, value); break;
    case BNF: execute_bnf(processeur, value); break;

    case INP: execute_inp(processeur); break;
    case OUT: execute_out(processeur); break;
    case STP: execute_stp(processeur); break;

    default:
      raise_error("ERROR : mnemonique inconnu");
  }
}

int16_t somme(int16_t a, int16_t b){
  return (int16_t)((a + b) & MASQUE_VALEUR_MEMOIRE);
}
int16_t sub(int16_t a, int16_t b){
  return (int16_t)((a - b) & MASQUE_VALEUR_MEMOIRE);
}

// Chargement, stockage et calculs sur ACC
void execute_lda(M2M *processeur, int16_t valeur){
  processeur->ACC = valeur;
}
void execute_sta(M2M *processeur, int16_t adresse){
  if (adresse < 0 || adresse >= TAILLE_MEMOIRE) {
    raise_error("err out of memory");
    return;
  }
  processeur->memoire[adresse] = processeur->ACC;
}
void execute_ada(M2M *processeur, int16_t valeur){
  processeur->ACC = somme(processeur->ACC, valeur);
}
void execute_sba(M2M *processeur, int16_t valeur){
  processeur->ACC = sub(processeur->ACC, valeur);
}

// Chargement, stockage et calculs sur XR
void execute_ldx(M2M *processeur, int16_t valeur){
  processeur->XR = valeur;
}
void execute_stx(M2M *processeur, int16_t adresse){
  if (adresse < 0 || adresse >= TAILLE_MEMOIRE) {
    raise_error("err out of memory");
    return;
  }
  processeur->memoire[adresse] = processeur->XR;
}
void execute_adx(M2M *processeur, int16_t valeur){
  processeur->XR = somme(processeur->XR, valeur);
}
void execute_sbx(M2M *processeur, int16_t valeur){
  processeur->XR = sub(processeur->XR,valeur);
}

// Comparaisons
void execute_cpa(M2M *processeur, int16_t valeur){
  if (processeur->ACC < valeur){
    processeur->SR |= FLAG_N;
    processeur->SR &= ~FLAG_Z; // Met à 0
  } else if (processeur->ACC == valeur){
    processeur->SR &= ~FLAG_N;
    processeur->SR |= FLAG_Z;
  } else if (processeur->ACC > valeur){
    processeur->SR &= ~(FLAG_N | FLAG_Z);
  }
}
void execute_cpx(M2M *processeur, int16_t valeur){
  if (processeur->XR < valeur){
    processeur->SR |= FLAG_N;
    processeur->SR &= ~FLAG_Z; // Met à 0
  } else if (processeur->XR == valeur){
    processeur->SR &= ~FLAG_N;
    processeur->SR |= FLAG_Z;
  } else if (processeur->XR > valeur){
    processeur->SR &= ~(FLAG_N | FLAG_Z);
  }
}

// Branchements
void execute_bri(M2M *processeur, int16_t adresse){
  if (adresse > 512){raise_error("err addresse out of band");}
  processeur->SR = (processeur->SR & ~MASQUE_PC) | adresse; 
}
void execute_bzt(M2M *processeur, int16_t adresse){
  int flag_z = processeur->SR & FLAG_Z;
  if (flag_z){
    execute_bri(processeur,adresse);
  }
}
void execute_bzf(M2M *processeur, int16_t adresse){
  int flag_z = processeur->SR & FLAG_Z;
  if(!flag_z){
    execute_bri(processeur,adresse);
  }
}
void execute_bnt(M2M *processeur, int16_t adresse){
  int flag_n = processeur->SR & FLAG_N;
  if(flag_n){
    execute_bri(processeur,adresse);
  }
}
void execute_bnf(M2M *processeur, int16_t adresse){
  int flag_n = processeur->SR & FLAG_N;
  if(!flag_n){
    execute_bri(processeur,adresse);
  }
}

// Entrée, sortie, arrêt
void execute_inp(M2M *processeur){
  int valeur;
  printf("? ");
  fflush(stdout);
  // Sur 9 bits : de -256 (signé) à 511 (non signé)
  if (scanf("%d", &valeur) != 1 || valeur < -256 || valeur > 511) {
    raise_error("ERROR : entree invalide");
    return;
  }
  processeur->ACC = (int16_t)(valeur & MASQUE_VALEUR_MEMOIRE);
}
void execute_out(M2M *processeur){
  int valeur = processeur->ACC & MASQUE_VALEUR_MEMOIRE;
  int signee = (valeur & 0x0100) ? valeur - 512 : valeur; // bit 8 = signe
  printf("%d (signe : %d)\n", valeur, signee);
}
void execute_stp(M2M *processeur){
  processeur->arret = 1;
}

int main() {
  M2M * processeur = read_file("binaires/addition.m2m-be.bin");

  while (!processeur->arret){
    executer_etape(processeur);
  }
  print_processeur(processeur);
  return 0;
}

