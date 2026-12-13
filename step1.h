#ifndef STEP1_H
#define STEP1_H

#include <stdbool.h>   
#include <stdint.h>
#include "assembleur.h"
// -----------------------------
// Les catalogues de codes
// ----------------------------
// typedef enum {
// 	OPD_AUCUN,
// 	OPD_DIRECT,
// 	OPD_INDIRECT,
// 	OPD_INDEXE,
//   OPD_COUNT
// } ModeOperande;

// typedef enum {
// 	LDA, STA, ADA, SBA,
// 	LDX, STX,	ADX, SBX,
// 	CPA, CPX,
// 	BRI, BZT, BZF, BNT, BNF,
// 	INP, OUT,
// 	STP,
//   MNEMONIQUE_COUNT // Nombre de mnémonique
// } Mnemonique;

#define TOUS        { true,  true,  true,  true  }
#define SANS_IMM    { false, true,  true,  true  }
#define IMM_SEUL    { true,  false, false, false }

// extern const char *const OPD_STR[OPD_COUNT];
// extern const char *const MNEMONIQUE_STR[MNEMONIQUE_COUNT];
extern const bool MODE_AUTORISE[MNEMONIQUE_COUNT][OPD_COUNT];

typedef struct {
  int16_t valeur;
  int8_t mode;
  int8_t  mnemonique;
} Binaire_Instr;

#define MASQUE_VALEUR 0x0FF80
#define MASQUE_MODE 0x0060
#define MASQUE_MNEMONIQUE 0x001F

// ----------------------------
// Déclaration des Fonctions
// ----------------------------
void raise_error (char * message);

// Lecture d'une instruction en binaire
Binaire_Instr  * read_binaire_instr (int16_t instruction);
// Affiche les valeurs d'une instruction
void print_str_binaire(Binaire_Instr * instruction);
// Vérifie mode adressage
bool mode_adressage_autorise (Binaire_Instr * instruction);
int16_t complement_deux_inverse (int16_t i);


#endif
