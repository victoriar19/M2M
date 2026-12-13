#ifndef ASSEMBLEUR_H
#define ASSEMBLEUR_H

#include <stdbool.h>   
#include <stdint.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <stdint.h>

// char * separateur_str;
// int nb_instruction;
#define ODP_INVALIDE (-1)
#define INT_TO_LARGE (-256)
// Définition des types
typedef enum {
	OPD_AUCUN,
	OPD_DIRECT,
	OPD_INDIRECT,
	OPD_INDEXE,
  OPD_COUNT
} ModeOperande;

typedef enum {
	LDA, STA, ADA, SBA,
	LDX, STX,	ADX, SBX,
	CPA, CPX,
	BRI, BZT, BZF, BNT, BNF,
	INP, OUT,
	STP,
  MNEMONIQUE_COUNT // Nombre de mnémonique
} Mnemonique;

typedef struct {
  Mnemonique  mnemonique;
  ModeOperande mode;
  char* value;
} Instr;

typedef struct {
  int mnemonique;
  int mode;
  int value;
} Instr_binaire;

// Liste d'instruction (programme)
typedef struct struct_list_instr {
    Instr *instr;
    struct struct_list_instr *next;
} list_instr;
// Liste d'instruction binaire
typedef struct struct_list_instr_binaire {
    Instr_binaire *instr;
    struct struct_list_instr_binaire *next;
} list_instr_binaire;

// Table des symboles
typedef struct table {
  char *symbole;
  int value;
  struct table *next;
}table_symbole;

// // Constante et variables globale
// int numero_instruction = 0;
// table_symbole *table = NULL;
// const int LEN_MOT = 16;
// const int MAX_NB_MOTS = 512;
// const int LEN_VARIABLE = 9;
// int nb_variable = 0;
// int nb_instruction = 0;
// int nb_symboles = 0;
// const char * separateur_str = "----------------------";


// Tableau
extern const char *const OPD_STR[OPD_COUNT];
extern const char *const MNEMONIQUE_STR[MNEMONIQUE_COUNT];// Déclaration des fonctions
// -------------------------
// Error
void error (char * str );
// Info globale de la traduction
void print_info_prog ();
// -------------------------------
// Fonctions parsesing instruction
// -------------------------------
Instr * parse_instruction (char line[256]);
Mnemonique parse_mnemonique (char *mnemonique);
ModeOperande parse_mode_adressage (char *operande);

// Fonctions sur les instructions
// Affichage
void print_instruction (Instr * instruction);

// ----------------------
// Parsing Programme
// ----------------------
// Lecture du fichier ligne par ligne
list_instr * parse_file (char * file_name);

// Fonction utilitaire list_instr
list_instr * add_instruction (list_instr * liste_instructions, Instr *instruction);
void print_list_instructions (list_instr * liste_instructions);


//-------------------------------------
// Convertion l'instruction en bianaire
//-------------------------------------
//Fonction utilitaire Instr_binaire
void print_instruction_binaire (Instr_binaire * instruction_binaire);

// Convertion instruction en binaire
Instr_binaire * instruction_to_instruction_binaire (Instr * instruction);
// 
bool is_chaine_digit (char * str);
// Convertion en entier
int to_int (char * str);
// valeur table des symboles
int value_symbole (char * str);

// Fonction utilitaire list_instr_binaire
list_instr_binaire * add_instruction_binaire (list_instr_binaire * liste_instructions_binaires, Instr_binaire *instruction_binaire);
void print_list_instructions_binaire (list_instr_binaire * liste_instructions_binaires);

list_instr_binaire * programme_to_binaire (list_instr * liste_instructions); 

// ---------------------------------------------
// Ecrir le programme dans le fichier en binaire
// ---------------------------------------------
uint16_t instruction_binaire_to_int (Instr_binaire * instruction_binaire);
void write_binaire (list_instr_binaire * liste_instructions_binaires, char * file_name);

bool write_instruction (FILE *f, uint16_t instruction);

// ----------------------------------------------
// Gestion des labels, variable directive
// ----------------------------------------------
bool is_directive (char * line);
void add_label(char *label);
int add_variable(char *variable);
int value_symbole (char *symbole);
// Utilitaire table des symboles
table_symbole *add_symbole (table_symbole * table, char * symbole, int value);
void print_symbole (table_symbole * symbole);
void print_table_symboles (table_symbole * table);

void assembleur (char * file_name,char * file_name_binaire);
 
#endif
