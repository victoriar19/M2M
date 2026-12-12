#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>


typedef enum {
	OPD_AUCUN,
	// OPD_VALEUR,
	OPD_DIRECT,
	OPD_INDIRECT,
	OPD_INDEXE,
  OPD_COUNT
} ModeOperande;

static const char *const OPD_STR[] = {
  [OPD_AUCUN] = "", [OPD_DIRECT]= "&",
  [OPD_INDIRECT] = "*", [OPD_INDEXE]= "#" 
};


typedef enum {
	LDA, STA, ADA, SBA,
	LDX, STX,	ADX, SBX,
	CPA, CPX,
	BRI, BZT, BZF, BNT, BNF,
	INP, OUT,
	STP,
  MNEMONIQUE_COUNT // Nombre de mnémonique
} Mnemonique;


// Pb avec les valeurs ici :

static const char *const MNEMONIQUE_STR[] = {
  "LDA", "STA", "ADA", "SBA", 
  "LDX", "STX", "ADX", "SBX",
  "CPA", "CPX",
  "BRI", "BZT", "BZF", "BNT", "BNF",
  "INP", "OUT", 
  "STP"
};


typedef struct {
  int16_t valeur;
  int8_t operande;
  int8_t  mnemonique;
} Binaire_Instr;

#define MASQUE_VALEUR 0xFF80
#define MASQUE_OPERANDE 0x0060
#define MASQUE_MNEMONIQUE 0x001F


Binaire_Instr  read_binaire_instr (int16_t test_instruction){
  Binaire_Instr res;
  res.valeur = (test_instruction & MASQUE_VALEUR) >> 7;
  res.operande = (test_instruction & MASQUE_OPERANDE) >> 5;
  res.mnemonique = test_instruction & MASQUE_MNEMONIQUE;
  return res;
}


int main(){
  int16_t test_instruction = 0b0000001000000001;
  Binaire_Instr res = read_binaire_instr(test_instruction);
  printf("valeur=%d, operande=%d, mnemonique=%d\n", res.valeur, res.operande, res.mnemonique);
  return 0;
}

