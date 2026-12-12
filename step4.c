#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <stdint.h>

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
  int8_t mnemonique : 5;
  int8_t mode : 2;
  int16_t value : 9;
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

bool is_digit_chaine (const char * chaine);
int chaine_digit_to_int (char * chaine);
list_instr * add_instruction (list_instr *instructions, Instr *instr);
void print_liste_intr (list_instr *instructions);
void print_instruction_binaire (Instr_binaire *instr);




static const char *const MNEMONIQUE_STR[] = {
  [LDA] = "LDA", [STA] = "STA", [ADA] = "ADA", [SBA] = "SBA",
  [LDX] = "LDX", [STX] = "STX", [ADX] = "ADX", [SBX] = "SBX",
  [CPA] = "CPA", [CPX] = "CPX",
  [BRI] = "BRI", [BZT] = "BZT", [BZF] = "BZF", [BNT] = "BNT", [BNF] = "BNF",
  [INP] = "INP", [OUT] = "OUT",
  [STP] = "STP"
};

static const char *const OPD_STR[] = {
  [OPD_AUCUN] = "", [OPD_DIRECT]= "&",
  [OPD_INDIRECT] = "*", [OPD_INDEXE]= "#" 
};



#define MNEMONIQUE_INVALIDE (-1)
int get_mnemonique (char * mnemo){
  // Retourne la valeur de l'enum correspondant à la mnémonique
  if (mnemo == NULL)return MNEMONIQUE_INVALIDE;
  // Parcour les mnemoniques
  for (int i = 0; i < MNEMONIQUE_COUNT; i ++){
    // si les chaine de caractère son identique on à trouver 
    // l'enum de la mnémonique.
    if (MNEMONIQUE_STR[i] != NULL  && strcmp(MNEMONIQUE_STR[i],mnemo) == 0)
    {
      return i;
    }
  }
  return MNEMONIQUE_INVALIDE;
}

#define ODP_INVALIDE (-1)
int get_operande (char * op){
  if (op == NULL)return ODP_INVALIDE;

  for (int i = 0; i < OPD_COUNT; i ++){
    // printf("OPD_STR[i] = %c \n", OPD_STR[i]);
    if (OPD_STR[i] != NULL && (char)OPD_STR[i][0] == (char)op[0])
    {
      return i;
    }
  }
  return ODP_INVALIDE;
}

int chaine_to_int (char * str){
  int n;

  if (sscanf(str, "%d", &n) == 1) {
    return n;
    // printf("Entier : %d\n", n);
  }
  return 0;
}



Instr * read_instr (char *line){
  // Enlève lesligne commentées
  if ((char)line[0] == (char)'*'){
    return NULL;
  }
	// Si le premier caractère n'est pas un espace : on met dans label puis dans mnemonique puis dans operande
  // Tokenization de l'instruction
	char *token = strtok(line," ");
	char *label = NULL;
  char *mnemonique;
  char *operande;
	if ((char)line[0] != (char)' '){
		label = token;
    mnemonique = strtok(NULL," ");
    operande = strtok(NULL," ");
	}else {
    mnemonique = token;
    operande = strtok(NULL," ");
  }

  // Séparation opérande valeur
  int op_code = get_operande(&operande[0]);
  char * value;
  switch (op_code) {
    case OPD_INDEXE:
    case OPD_DIRECT:
    case OPD_INDIRECT:
    //case OPD_AUCUN:
      op_code = get_operande(&operande[0]);
      value = operande + 1; // Pointe juste après le premier caractère
      break;

    case ODP_INVALIDE:
      // Cas où il n'y a pas de préfixe (&, * ou #)
      op_code = 0;
      value = operande;
      break;
  }
  // Création d'une struct mnémonique
  Instr * instruction = malloc(sizeof(Instr));
  instruction->mnemonique = get_mnemonique(mnemonique);
  instruction->mode = op_code;
  instruction->value = strdup(value);
  return instruction;
}

void print_instruction (Instr *instr){
  if (instr == NULL){
    printf("Instrution : NULL\n");
    return ;
  }
  const char * mnemo = MNEMONIQUE_STR[instr->mnemonique];
  const char *operande = OPD_STR[instr->mode];
  char * value = instr->value;

  printf("Instruction : %s %s%s\n",mnemo, operande, value);
}

Instr_binaire * instr_to_instr_binaire (Instr * instr){
  // convertion de value en int ou remplacement du label
  int16_t value; 
  // Corriger vérifier que c num
  if (is_digit_chaine(instr->value)){
    value = (int16_t)chaine_digit_to_int(instr->value);
  }else {
    //Gestion des labels des directives
  }

  Instr_binaire * instr_binaire = malloc(sizeof(Instr_binaire));
  instr_binaire->mnemonique = (int8_t)instr->mnemonique;
  instr_binaire->mode = (int8_t)instr->mode;
  instr_binaire->value = value;
  return instr_binaire;
}

bool is_digit_chaine (const char * chaine){
  // Vérifie que la chaine est bien composé de terme alphanumérique
  if (chaine == NULL || *chaine=='\0'){
    return false;
  }
  int i = 0;
  if ((char)chaine[0] == (char)'-'){
    i ++;
  }

  for (;chaine[i] != '\0';i++){
    if (!isdigit((char)chaine[i])){
      return false;
    }
  }
  return true;
}

int chaine_digit_to_int (char * chaine){
  if (chaine == NULL || *chaine == '\0'){
    return 0;
  }
  int n = 0;

  if ((char)chaine[0]==(char)'-' && (char)chaine[1]!=(char)'\0'){
    memmove(chaine, chaine + 1, strlen(chaine));
    if (sscanf(chaine, "%d", &n)){
      int16_t masque = 0b111111111;
      int16_t compl = (n ^ masque) + 0b1;
      printf("n : %b\n masque : %b \n complément à 2 : %b\n",n,masque,compl);
      return compl;
    }
  }

  if (sscanf(chaine, "%d", &n) == 1) {
    return n;
  }
  printf("Conversion impossible\n");
  return -1;
  
}

// Outils liste chainée list_instr
list_instr * add_instruction (list_instr *instructions, Instr * instr){
  list_instr *tmp = instructions;
  list_instr *new_element = malloc(sizeof(list_instr));
  new_element->instr = instr;
  new_element->next = NULL;
  if (instructions == NULL){
    return new_element;
  }
  while (tmp->next != NULL){
    tmp = tmp->next;
  }
  tmp->next = new_element;
  return instructions;
}
void print_liste_intr(list_instr *l) {
    for (; l != NULL; l = l->next)
        print_instruction(l->instr);
}
// Outils liste chainé list_instr_binaire
list_instr_binaire * add_instruction_binaire (list_instr_binaire *instructions, Instr_binaire * instr){
  list_instr_binaire *tmp = instructions;
  list_instr_binaire *new_element = malloc(sizeof(list_instr_binaire));
  new_element->instr = instr;
  new_element->next = NULL;
  if (instructions == NULL){
    return new_element;
  }
  while (tmp->next != NULL){
    tmp = tmp->next;
  }
  tmp->next = new_element;
  return instructions;
}
void print_liste_instr_binaire(list_instr_binaire *l) {
    for (; l != NULL; l = l->next)
        print_instruction_binaire(l->instr);
}

void print_instruction_binaire (Instr_binaire *instr){
  if (instr == NULL)return ;
  printf("%09b\n",instr->value);
  // int16_t n = instr->value & 0b0000000111111111;
  printf("%09b%02b%05b\n",instr->value,instr->mode,instr->mnemonique);
}

list_instr * read_file (char *file_name){
	// Lecture du fichier
  list_instr *programme;
	FILE *fp;
	if ( (fp = fopen(file_name, "r")) == NULL) {
		perror(file_name);
		return NULL;
	} else {
		// Buffer (voir la taille)
		char line[256];
		while ((fgets(line, sizeof(line), fp)) != NULL ) {
			// printf("%s \n",line);
      line[strcspn(line, "\r\n")] = '\0';
      Instr * instruction = read_instr(line);
      // print_instruction(instruction);
      if (instruction != NULL){
        programme = add_instruction(programme,instruction);
      }
		}
	}
  print_liste_intr(programme);
	fclose(fp);
  return programme;
}

list_instr_binaire * list_instr_to_binaire (list_instr *programme){
  if (programme==NULL)return NULL;


}


int main () {
  // char file[]= "exemples/addition.m2m";
  // list_instr *programme = read_file(file);
  // char line[256] = " STP 0";
  // Instr * instr = read_instr(line);
  // print_instruction(instr);
  //chaine_alnum_to_int("-12");
  char line[] = " LDA -5";
  Instr *i = read_instr(line);
  Instr_binaire *b = instr_to_instr_binaire(i);
  print_instruction_binaire(b);


}
