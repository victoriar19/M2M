#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>
#include "step1.h"
// -----------------------------
// Les catalogues de codes
// ----------------------------
// typedef enum {
// 	OPD_AUCUN,
// 	// OPD_VALEUR,
// 	OPD_DIRECT,
// 	OPD_INDIRECT,
// 	OPD_INDEXE,
//   MODE_COUNT
// } ModeOperande;

// const char *const OPD_STR[] = {
//   [OPD_AUCUN] = "", 
//   [OPD_DIRECT]= "&",
//   [OPD_INDIRECT] = "*", 
//   [OPD_INDEXE]= "#" 
// };


// typedef enum {
// 	LDA, STA, ADA, SBA,
// 	LDX, STX,	ADX, SBX,
// 	CPA, CPX,
// 	BRI, BZT, BZF, BNT, BNF,
// 	INP, OUT,
// 	STP,
//   MNEMONIQUE_COUNT // Nombre de mnémonique
// } Mnemonique;
//
// const char *const MNEMONIQUE_STR[] = {
//   "LDA", "STA", "ADA", "SBA", 
//   "LDX", "STX", "ADX", "SBX",
//   "CPA", "CPX",
//   "BRI", "BZT", "BZF", "BNT", "BNF",
//   "INP", "OUT", 
//   "STP"
// };


// #define TOUS        { true,  true,  true,  true  }
// #define SANS_IMM    { false, true,  true,  true  }
// #define IMM_SEUL    { true,  false, false, false }

const bool MODE_AUTORISE[MNEMONIQUE_COUNT][OPD_COUNT] = {
    [LDA] = TOUS, [STA] = SANS_IMM, [ADA] = TOUS, [SBA] = TOUS,
    [LDX] = TOUS, [STX] = SANS_IMM, [ADX] = TOUS, [SBX] = TOUS,
    [CPA] = TOUS, [CPX] = TOUS,
    [BRI] = TOUS, [BZT] = TOUS, [BZF] = TOUS, [BNT] = TOUS, [BNF] = TOUS,
    [INP] = IMM_SEUL, [OUT] = IMM_SEUL,
    [STP] = IMM_SEUL
};


// typedef struct {
//   int16_t valeur;
//   int8_t mode;
//   int8_t  mnemonique;
// } Binaire_Instr;

// #define MASQUE_VALEUR 0xFF80
// #define MASQUE_MODE 0x0060
// #define MASQUE_MNEMONIQUE 0x001F

// ----------------------------
// Déclaration des Fonctions
// ----------------------------
// void raise_error (char * message);

// Lecture d'une instruction en binaire
// Binaire_Instr  * read_binaire_instr (int16_t instruction);
// Affiche les valeurs d'une instruction
// void print_str_binaire(Binaire_Instr * instruction);
// Vérifie mode adressage
// bool mode_adressage_autorise (Binaire_Instr * instruction);

void raise_error (char * message){
  printf("\n%s", message);
  exit(EXIT_FAILURE);
}


Binaire_Instr  * read_binaire_instr (int16_t instruction){
  Binaire_Instr * res = malloc(sizeof(Binaire_Instr));
  res->valeur = (instruction & MASQUE_VALEUR) >> 7;
  res->mode = (instruction & MASQUE_MODE) >> 5;
  res->mnemonique = instruction & MASQUE_MNEMONIQUE;
  if (res->mnemonique >= MNEMONIQUE_COUNT || res->mnemonique < 0){
    raise_error("err op code");
  }else if (!mode_adressage_autorise(res)) {
    raise_error("err addr mode");
  }
  return res;
}
int16_t complement_deux_inverse (int16_t i){
  return (int16_t)(i - 1) ^ 0xFFFF;
}

void print_str_binaire(Binaire_Instr * instruction){
  // printf("Instruction : valeur=%b, mode=%s, mnemonique=%s\n", 
  //        instruction->valeur, 
  //        OPD_STR[instruction->mode], 
  //        MNEMONIQUE_STR[instruction->mnemonique]
  //        );
  int16_t valeur = instruction->valeur;
  if (valeur & 0x00100){
    valeur = -((valeur - 1)^0x01FF);
    //printf("valeur - 1 = %b",valeur-1)
  }
  printf(" %s %c%d",MNEMONIQUE_STR[instruction->mnemonique],(char)OPD_STR[instruction->mode][0],valeur);
}

bool mode_adressage_autorise (Binaire_Instr * instruction){
  return (bool)MODE_AUTORISE[instruction->mnemonique][instruction->mode];
}





// int main(){
//   int16_t instruction_binaire = 0x0485;//0x02d8;//0x0485;//0xFD80;//0x0280;
//   Binaire_Instr * instruction = read_binaire_instr(instruction_binaire);
//   print_str_binaire(instruction);
//
//   return 0;
// }


