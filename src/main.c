#include <stdbool.h>    // bool, true, false
#include <stdio.h>      // printf, fflush, getline, perror
#include <stdlib.h>     // free, getenv, EXIT_SUCCESS
#include <string.h>     // strcmp, strlen
#include <unistd.h>     // getcwd, chdir, fork, execvp, _exit
#include <sys/wait.h>   // waitpid

#include "StringVector.h"   // split_line, string_vector_...

static void do_pwd( void );
static void do_cd( const struct StringVector *args );

int
main( int argc, char **argv )
{
    (void)argc;
    (void)argv;

    char *line      = NULL; //ligne du shell
    size_t capacity = 0;    //capacity de la ligne du shell
    bool running    = true; //booléen pour exécuter le minishell

    while (running) { //Exécution du minishell
        printf("> ");
        fflush( stdout );

        if (getline(&line, &capacity, stdin) == -1) {  //CTRL-D :
            printf("\n");                               //ligne suivante
            break;                                      //fin de saisie
        }

        struct StringVector mots = split_line(line);    //Split chaque mot de la ligne

        if (string_vector_size(&mots) > 0 ) {           //Si il y a au moints 1 mots (taille > 0)
            char *nom = string_vector_get( &mots, 0 );  //nom prend le 0ème (1er) mot

            if (strcmp(nom, "exit") == 0) {             //Si on tape exit
                running = false;
            }
            else if (strcmp(nom, "help") == 0){         //Si on tape help
                printf("Commandes internes : exit, help, pwd, cd \n");
                printf("Commandes externes : !commandes arguments \n");
            }
            else if (strcmp(nom, "pwd") == 0){          //Si on tape pwd
                do_pwd();
            } else if (strcmp(nom, "cd") == 0){         //Si on tape cd
                do_cd(&mots);
            } else {
                printf("commande introuvable : %s \n", nom);
            }
        }
        string_vector_free(&mots);
    }

    free(line);
    return EXIT_SUCCESS;
}

static void
do_pwd() {
    char dossier[1024]; 
    if (getcwd(dossier, (sizeof(dossier))) != NULL ){
        printf("%s\n", dossier);
    } else {
       perror("pwd");
    }
}

static void
do_cd(const struct StringVector *args){
    const char *cible;
    if (string_vector_size(args)>1){
        cible = string_vector_get(args,1);
    } else {
        cible = getenv("HOME");
    } if (cible==NULL || chdir(cible) != 0){
        perror("cd");
    }
}