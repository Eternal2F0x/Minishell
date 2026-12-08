# MiniShell

Interpréteur de commandes Unix écrit en C,  
réalisé dans le cadre de la SAE de la ressource
**R3.05 – Programmation Système** (BUT Informatique, IUT de Bordeaux).

## Auteurs

- Antonin NAULEAU
- Gabriel BACQUEZ

## Compilation

```sh
make          # produit l'exécutable ./myshell
make clean    # supprime les .o et l'exécutable
```

Compilateur : `gcc -Wall -Wextra -pedantic`

## Utilisation

```sh
./myshell
```

## Organisation du code

```
.
├── Makefile
├── README.md
└── src/
    ├── main.c            boucle principale : lecture, découpage, exécution
    ├── StringVector.c/h  vecteur de chaînes (fourni)
    └── Les modules..     
```
