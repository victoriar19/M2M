# M2M

## But du projet : 

L'objectif de ce projet était de simuler un microprocesseur M2M avec 2 outils :

1- Le Simulateur :

Il charge un binaire puis exécute les instructions. Il suit également la notation big-endian.

2- L'Assembleur :

Il traduit un fichier texte en binaire. Et l'écrit dans un fichier en suivant la notation big-endian.

---

## Comment exécuter le programme ? 

```bash
gcc main.c assembleur.c step1.c step2.c step4.c -o main
```

```bash
./main exemples/(fichier au choix) binaires/addition.m2m-be.bin
```

---

## Bilan : 

Ce projet a été très enrichissant dans la compréhension du langage assembleur par le biais du langage C.
Nous avons rencontré de nombreux problèmes car nous manquions de rigueur dans notre code ce qui nous a poussé à recommencer du début certaines parties. 
Cependant, nous avons su anticiper des problèmes en nous mettant d'accord de la notation utilisée dès le début (big endian ou little endian).

---

##  Jeu de tests démontrant le fonctionnement :

### Test 1 : 

```bash
gcc main.c assembleur.c step1.c step2.c -o main
```

```bash
./main exemples/addition_variable.m2m binaires/addition.m2m-be.bin
```

Le test a fonctionné car l'assembleur a transformé chaque ligne en un nombre de 16bits et que le simulateur a relu ces nombres dans le bon ordre et les a exécutés. 

### Test 2 : 

```bash
gcc main.c assembleur.c step1.c step2.c -o main
```

```bash
./main exemples/addition.m2m binaires/addition.m2m-be.bin
```

On voit que ACC = 8 en binaire ce qui correspond bien à 5 (LDA 5) + 3 (ADA 3)

### Test 3 : 

```bash
gcc main.c assembleur.c step1.c step2.c -o main
```

```bash
./main exemples/branch.m2m binaires/addition.m2m-be.bin
```

Le test fonctionne : ok = 4 et LDA -1 = 0xFF80 le simulateur a fait chaque instruction dans l'ordre, y compris BNT qui ne saute pas car N vaut 0

