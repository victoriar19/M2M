# M2M

---

## But du projet : 

L'objectif de ce projet était de créer un outils capable de convertir un fichier binaire vers assembleur et inversement. 
Il a été découpé en 2 grandes parties : 
1- La partie Simulateur
2- La partie Assembleur

---

## Comment exécuter le programme ? 

gcc main.c assembleur.c step1.c step2.c step4.c -o main

./main exemples/(fichier au choix) binaires/addition.m2m-be.bin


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


---

## Bilan : 

Ce projet a été très enrichissant dans la compréhension du langage assembleur par le biais du langage C.
Nous avons rencontré de nombreux problèmes car nous manquions de rigueur dans notre code ce qui nous a poussé à recommencer du début certaines parties. 
Cependant, nous avons su anticiper des problèmes en nous mettant d'accord de la notation utilisée dès le début (big endian ou little endian).