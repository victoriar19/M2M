# M2M
---

## SIMULATEUR




---

## ASSEMBLEUR

<!--
### Grammaire

```
Programme -> Programme Line 
line -> Instr
      | Directive
      | Commentaire
Instr -> label " " mnemonique " " adressage valeur
       | " " mnemonique " " adressage valeur
adressage -> "" | "&" | "*" | "#"
valeur -> sign digit digit digit
sign -> 
label -> letter
       | letter letter
       | letter letter letter
       | letter letter letter letter
```
-->

### Gestion des symboles

Les symboles sont en adresse **absolu** dans le binaire.

### Binaire

Notation utilisé : **Big endian**

## Comment exécuter le programme ? 

gcc main.c assembleur.c step1.c step2.c step4.c -o main

./main exemples/(fichier au choix) binaires/addition.m2m-be.bin