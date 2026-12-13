#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <stdint.h>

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

// Constante et variables globale
int numero_instruction = 0;
table_symbole *table = NULL;
const int LEN_MOT = 16;
const int MAX_NB_MOTS = 512;
const int LEN_VARIABLE = 9;
int nb_variable = 0;
int nb_instruction = 0;
int nb_symboles = 0;
const char * separateur_str = "----------------------";
#define ODP_INVALIDE (-1)
#define INT_TO_LARGE (-256)

// Tableau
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

// Déclaration des fonctions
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


void assembleur (char * file_name_m2m, char * file_name_binaire);

// bool is_digit_chaine (const char * chaine);
// int chaine_digit_to_int (char * chaine);
// list_instr * add_instruction (list_instr *instructions, Instr *instr);
// void print_liste_intr (list_instr *instructions);
// void print_instruction_binaire (Instr_binaire *instr);

// Définition fonction error
void error (char * str ){
  printf("\n Error : %s\n",str);
  exit(EXIT_FAILURE);
}

// Print info prog
void print_info_prog (){
  printf("\n\n%s Info Programme %s", separateur_str,separateur_str);
  printf("\n - Nombre d'instructions : %d", nb_instruction);
  printf("\n - Nombre de symboles : %d", nb_symboles);
  printf("\n - Nombre de vairables : %d", nb_variable);
  printf("\n - Nombre de mots maximum : %d", MAX_NB_MOTS);
  // float size_use = (((LEN_MOT * nb_instruction + LEN_VARIABLE * nb_variable) / LEN_MOT)/MAX_NB_MOTS)*100;
  // printf("\n - Pourcentage mots utilisé : %d \%", size_use);
}

// Définition fonction parssing
/*
 * parse_instruction
 * return : 
 *    - NULL si commantaire
 *    - Instr si l'instruction est lisible
 * NOTE: Gestion des label Fait
 * */
Instr * parse_instruction (char line[256]){
  // Skip les lignes de commantaire
  if ((char)line[0] == (char)'*'){
    return NULL;
  }
  // Tokenization de l'instruction
  const char *delim = " \n";
  char * token = strtok(line,delim);
  // printf("\nDEBUG : premier token : %s\n",token);

  // Déclaration des variables
  char * label_char;
  char * mnemo_char;
  char * operande_char;

  // Label
  if (isalnum((char)line[0])){
    // Gestion label
    label_char = token;
    mnemo_char = strtok(NULL,delim);
    add_label(label_char);
    // printf("DEBUG : label = %s\n",label_char);
  } else {
    mnemo_char = token; 
  }

  operande_char = strtok(NULL,delim);

  // DEBUG
  // printf("DEBUG : mnemo = %s, operande = %s\n",mnemo_char,operande_char);
  // Parse mnemonique
  Mnemonique mnemo = parse_mnemonique(mnemo_char);
  // printf("DEBUG : code mnemo = %d\n",mnemo);
  // Parse mode adressage
  ModeOperande mode = parse_mode_adressage(operande_char);
  // printf("DEBUG : code mode = %d\n mode = %c",mode,OPD_STR[mode]);
  char * value_char = strtok(strdup(operande_char),OPD_STR[mode]);

  // Déclaration et affectation de Instr
  Instr * instruction = malloc(sizeof(Instr));
  instruction->mnemonique = mnemo;
  instruction->mode = mode;
  instruction->value = strdup(value_char);

  return instruction;
}
/* Fonction parsing mnemonique
 * Return :
 *    - enum correspondant
 * Error : 
 *    - si pas de mnemonique ou non reconue exit le code 
 *    */
Mnemonique parse_mnemonique (char *mnemonique){
  // Retourne la valeur de l'enum correspondant à la mnémonique
  if (mnemonique == NULL){
    error("Mnémonique Invalide");
  }
  // Parcour les mnemoniques
  for (int i = 0; i < MNEMONIQUE_COUNT; i ++){
    // si les chaine de caractère son identique on à trouver 
    // l'enum de la mnémonique.
    if (MNEMONIQUE_STR[i] != NULL  && strcmp(MNEMONIQUE_STR[i],mnemonique) == 0)
    {
      return i;
    }
  }
  // return MNEMONIQUE_INVALIDE;
  error("Mnémonique Invalide");
}
/* Fonction parsing mode adressage
 * Return :
 *    - enum correspondant
 *    - invalide mode si non reconue
 * Error : 
 *    - si pas de operande exit le code 
 *    */
ModeOperande parse_mode_adressage (char *operande){
  if (operande== NULL){
    error("Operande NULL");
  } 
  // Récupère le mode d'adressage
  char mode = (char)operande[0];
  
  // Cherche dans la table l'enum correspondant
  for (int i = 0; i < OPD_COUNT; i ++){
    // printf("OPD_STR[i] = %c \n", OPD_STR[i]);
    if (OPD_STR[i] != NULL && (char)OPD_STR[i][0] == mode)
    {
      return i;
    }
  }
  // mode non trouvé
  return OPD_AUCUN;
}

// print_instruction
void print_instruction (Instr * instruction){
  const char * mnemo = MNEMONIQUE_STR[instruction->mnemonique];
  const char * mode = OPD_STR[instruction->mode];
  printf("\nInstruction : %s %s%s\n - mnemo = %d, mode = %d, value = %s ",
         mnemo, mode, instruction->value,
         instruction->mnemonique, instruction->mode,
         instruction->value
         );
}

/*
 * parse_file
 * Return :
 *    - liste d'instruction du fichier
 * Error : 
 *    - si le fichier n'existe pas
 *
 *  */
list_instr * parse_file (char * file_name){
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
      Instr * instruction = parse_instruction(line);
      // print_instruction(instruction);
      if (instruction != NULL){
        programme = add_instruction(programme,instruction);
        numero_instruction ++;
      }
    }
  }
  // print_liste_intr(programme);
  fclose(fp);
  nb_instruction = numero_instruction;
  return programme;
}

// Fonction utilitaire list_instr
/* add_instruction
 * Return : 
 *    - Ajoute une instruction à une liste d'instruction
 * */
list_instr * add_instruction (list_instr * liste_instructions, Instr *instruction){
  list_instr *tmp = liste_instructions;
  list_instr *new_element = malloc(sizeof(list_instr));
  new_element->instr = instruction;
  new_element->next = NULL;
  if (liste_instructions == NULL){
    return new_element;
  }
  while (tmp->next != NULL){
    tmp = tmp->next;
  }
  tmp->next = new_element;
  return liste_instructions;
}
/* print_list_instructions
 * affiche la liste d'instruction à la suite
 * */
void print_list_instructions (list_instr * liste_instructions){
  printf("\n%s Liste instruction : %d %s",separateur_str,liste_instructions == NULL,separateur_str);
  for (; liste_instructions != NULL; liste_instructions = liste_instructions->next){
    print_instruction(liste_instructions->instr);
  }
}

//-------------------------------------
// Convertion l'instruction en bianaire
//-------------------------------------
void print_instruction_binaire (Instr_binaire * instruction_binaire){
  printf("\nBinaire Instr : value = %b, mode = %b, mnemo = %b",
         instruction_binaire->value,
         instruction_binaire->mode,
         instruction_binaire->mnemonique
  );
}

// Convertion instruction en binaire
// TODO : Vérifier la syntaxe mnémonque possible avec ce mode d'adressage
Instr_binaire * instruction_to_instruction_binaire (Instr * instruction){
  // Vérifictation sintaxe

  // Création de l'instruction binaire
  Instr_binaire * instruction_binaire = malloc(sizeof(Instr_binaire));
  instruction_binaire->mnemonique = instruction->mnemonique;
  instruction_binaire->mode = instruction->mode;
  
  char * value = strdup(instruction->value);
  int value_int = INT_TO_LARGE;
  // convertion de la valeur
  // vérification que la valeur est composé de digit peux avoir '-' en premier caractère
  bool is_digit = is_chaine_digit(value);
  if (is_digit){
    // si vrai convertion en entier
    value_int = to_int(value);
    if (value_int == INT_TO_LARGE){
      error("ERROR : value error");
    }
  } else if ((value_int = value_symbole(value)) == -256) {
    // NOTE : Gestion des variables !!!!!
    value_int = add_variable(value);
    // error("ERROR : Label not suported");
  } 
  // {
  //   error("ERROR : value error");
  // }
  // TODO : si faux aller chercher dans la table des symbole
  // Si pas dans la table des symboles c'est une variables et faut
  // mettre l'adresse de la variable
  
  instruction_binaire->value = value_int;
  return instruction_binaire;
}

bool is_chaine_digit (char * str ){
  if (str == NULL || *str == '\0') return false;
  char * chaine = strdup(str);
  int i = 0;

  if ((char)chaine[0] == '-' && (char)chaine[1] != '\0'){
    i ++;
  }

  for (;i < strlen(chaine); i++){
    if (!isdigit((char)chaine[i])){
      return false;
    }
  }
  return true;

}

int to_int (char * str){
  if (str == NULL || *str == '\0'){
    error("ERROR : No value of one instruction");
  }
  char * chaine = strdup(str);

  int n = 0;
  if (str[0]== '-' &&  (char)chaine[1] != '\0'){
    // printf("DEBUG 1");
    memmove(chaine,chaine + 1, strlen(chaine));
    if (sscanf(chaine, "%d",&n)){
      if (n > 256){
        error("ERROR : value to large");
      }
      int masque = 511;
      int compl = (n ^ masque) + 1;
      // printf("compl = %b", compl);
      return compl;
    }
  }
  if (sscanf(chaine, "%d", &n) == 1) {
    if (n > 256){
      error("ERROR : value to large");
    }
    // printf("n = %b",n);
    return n;
  }
  return -256;
}

//
// // Fonction utilitaire list_instr_binaire
list_instr_binaire * add_instruction_binaire (list_instr_binaire * liste_instructions_binaires, Instr_binaire *instruction_binaire){
  list_instr_binaire *tmp = liste_instructions_binaires;
  list_instr_binaire *new_element = malloc(sizeof(list_instr_binaire));
  new_element->instr = instruction_binaire;
  new_element->next = NULL;
  if (liste_instructions_binaires == NULL){
    return new_element;
  }
  while (tmp->next != NULL){
    tmp = tmp->next;
  }
  tmp->next = new_element;
  return liste_instructions_binaires;
}

void print_list_instructions_binaire (list_instr_binaire * liste_instructions_binaires){
  printf("\n\n%s Liste instructions binaires : %b %s\n",separateur_str,liste_instructions_binaires == NULL,separateur_str);
  for (; liste_instructions_binaires != NULL; liste_instructions_binaires = liste_instructions_binaires->next){
    print_instruction_binaire(liste_instructions_binaires->instr);
  }
}

// ERROR si la taille de la variables utilisé est trop grande
list_instr_binaire * programme_to_binaire (list_instr * liste_instructions){
  if (liste_instructions == NULL){
    error("ERROR : Programme NULL");
  }
  list_instr_binaire * liste_instructions_binaires = NULL;
  for (; liste_instructions != NULL; liste_instructions = liste_instructions->next){
    Instr_binaire * instruction_binaire = instruction_to_instruction_binaire(liste_instructions->instr);
    liste_instructions_binaires = add_instruction_binaire(liste_instructions_binaires,instruction_binaire);
  }
  print_list_instructions_binaire(liste_instructions_binaires);
  int taille_variable = LEN_MOT * MAX_NB_MOTS;
  int taille_variable_utilise = LEN_MOT * nb_instruction + LEN_VARIABLE * nb_variable;
  if (taille_variable_utilise >= taille_variable) error("ERROR : Programme out of memory");
  return liste_instructions_binaires;
}
// NOTE : Utilisation du big endian !!!!
uint16_t instruction_binaire_to_int (Instr_binaire * instruction_binaire){
  print_instruction_binaire(instruction_binaire);
  return ((((instruction_binaire->value | 0x000) & 0x1FF) << 7 )
  |(((instruction_binaire->mode | 0x0) & 0x3) << 5) 
  | (((instruction_binaire->mnemonique | 0x00) & 0x1F)));
}


void write_binaire (list_instr_binaire * liste_instructions_binaires, char * file_name){
  FILE *fp;
  if ((fp = fopen(file_name, "wb")) == NULL){
    error("ERROR : File");
  }
  for (; liste_instructions_binaires != NULL; liste_instructions_binaires = liste_instructions_binaires->next){
    uint16_t instruction = (uint16_t) instruction_binaire_to_int(liste_instructions_binaires->instr);
    if (write_instruction(fp, instruction) != 0){
      fclose(fp);
      error("ERROR : writing error");
    }
  }

  fclose(fp);
}


bool write_instruction ( FILE *f, uint16_t instruction){
  uint8_t bytes[2];
  bytes[0] = instruction >> 8 & 0xFF; // byte de poid faible
  bytes[1] = instruction & 0xFF; // byte de poid faible
  printf("%b",instruction);
  return fwrite(bytes,1,2,f) == 2 ? 0 : -1;
}



//-----------------------------------------
// Gestion symboles et variables
//-----------------------------------------
// add_label
// error : error si label trop grand 
// NOTE : adressage absolue des symboles 
void add_label(char *label){
  if (strlen(label) > 4) error("ERROR : Label too large max len 4");
  table = add_symbole(table, label, numero_instruction* LEN_MOT);
}
// add_variable
// Retourne la valeur de l'addresse de la de la variables
// et l'ajoute à la table des symboles
int add_variable (char * variable){
  int adresse = LEN_MOT * nb_instruction + LEN_VARIABLE * nb_variable;
  // printf("DEBUG : %d * %d + %d * %d", LEN_MOT, nb_instruction, LEN_VARIABLE,nb_variable);
  if (adresse < -255 && adresse > 255)error("ERROR : Addresse too large");
  table = add_symbole(table, strdup(variable),adresse);
  nb_variable ++;
  return adresse;
}


// Cherche le label et retour sa valeur compris entre - 255 et 255
// retourne -256 si label non trouvé
// Error si valeur pas entre - 255 et 255
int value_symbole (char *symbole){
  table_symbole * tmp = table;
  for (;tmp != NULL; tmp = tmp->next){
    if (strcmp(tmp->symbole, symbole) == 0){
      if (tmp->value > 255 && tmp->value < -255) error("ERROR : Value symbole too large");
      return tmp->value;
    }
  }
  return INT_TO_LARGE;
}

//Utilitaire tables des symboles
table_symbole * add_symbole (table_symbole * table, char * symbole, int value){
  table_symbole *tmp = table;
  table_symbole *new_element = malloc(sizeof(table_symbole));
  new_element->symbole = strdup(symbole);
  new_element->value = value;
  new_element->next = NULL;
  nb_symboles ++;
  if (table == NULL){
    return new_element;
  }
  while (tmp->next != NULL){
    tmp = tmp->next;
  }
  tmp->next = new_element;
  return table;
}
// Affichage d'un symbole
void print_symbole (table_symbole * symbole){
  printf("\n- symbole : %s, value : %d",symbole->symbole, symbole->value);
}
// Affiche la table des symboles
void print_table_symboles (table_symbole * table){
  printf("\n\n\n%s Table des symboles %s\n", separateur_str,separateur_str);
  for (; table != NULL; table = table->next){
    print_symbole(table);
  }
}

void assembleur (char * file_name_m2m, char * file_name_binaire){
  // Fonction à décommenter pour faire l'ensemble du programme
  // ---------------------------------------------------------
  // TODO : Vérifier que la taille de la memoire ne dépasse pas 512 mots
  // char * file_name = "exemples/addition.m2m";
  // char * file_name_binaire = "binaires/addition";
  list_instr * programme = parse_file(file_name_m2m);
  printf("\n\n%s Programme %s\n ", separateur_str,separateur_str);
  print_list_instructions(programme);
  list_instr_binaire * binaire = programme_to_binaire(programme);
  write_binaire(binaire, file_name_binaire);
  print_table_symboles(table);
  print_info_prog();
}



int main (int argc, char *argv[]){
    if (argc == 3){
    assembleur(argv[1],argv[2]);
  }else {
    printf("il manque un arguments");
    return -1;
  }
  // Fonction à décommenter pour faire l'ensemble du programme
  // ---------------------------------------------------------
  // TODO : Vérifier que la taille de la memoire ne dépasse pas 512 mots
  
  // char * file_name = "exemples/addition.m2m";
  // char * file_name_binaire = "binaires/addition";
  // list_instr * programme = parse_file(file_name);
  // printf("\n\n%s Programme %s\n ", separateur_str,separateur_str);
  // print_list_instructions(programme);
  // list_instr_binaire * binaire = programme_to_binaire(programme);
  // write_binaire(binaire, file_name_binaire);
  // print_table_symboles(table);
  // print_info_prog();


  
  // char * chaine = "250";
  // to_int(chaine);// printf("bool : %d",is_chaine_digit(chaine));



  // char line1[256] = " LDA &5";
  // Instr * instruction = parse_instruction(line1);
  // print_instruction(instruction);
  //
  // Instr_binaire * instruction_binaire = instruction_to_instruction_binaire (instruction);
  // print_instruction_binaire(instruction_binaire);
  // printf("\n binaire : %16b",instruction_binaire_to_int(instruction_binaire));
  
  // Table des symboles
  // add_label("main");
  // numero_instruction ++;
  // add_label("five");
  // numero_instruction ++;
  // print_symbole(table);
  // print_table_symboles(table);
  // printf("\nvalue : %d",value_symbole("bleu"));
  // char * str = "main";
  // printf("\ntaille chaine : %d",strlen(str));
}
