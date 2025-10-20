#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char titolo[100];
    char autore[100];
} Canzone;

static char *const filename = "../canzoni.dat";

// Funzione per verificare se il file esiste
int file_esiste(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file) {
        fclose(file);
        return 1;
    }
    return 0;
}

// Funzione per leggere la libreria di canzoni da file
Canzone *leggi_libreria(const char *filename, int *dim) {
    FILE *fileBinario = fopen(filename, "rb");
    if (fileBinario == NULL) {
        printf("Errore: impossibile aprire il file '%s'\n", filename);
        *dim = 0;
        return NULL;
    }

    // Leggiamo la dimensione della libreria
    fread(dim, sizeof(int), 1, fileBinario);

    // Allochiamo la libreria
    Canzone *libreria = malloc(sizeof(Canzone) * (*dim));
    if (libreria == NULL) {
        printf("Errore di allocazione.\n");
        fclose(fileBinario);
        *dim = 0;
        return NULL;
    }

    // Leggiamo le canzoni effettive
    fread(libreria, sizeof(Canzone), *dim, fileBinario);
    fclose(fileBinario);

    return libreria;
}

// Funzione per salvare la libreria su file
void salva_libreria(const char *filename, Canzone *libreria, int dim) {
    FILE *fileBinarioWrite = fopen(filename, "wb");
    if (fileBinarioWrite == NULL) {
        printf("Errore: impossibile aprire il file '%s' per la scrittura\n", filename);
        return;
    }

    fwrite(&dim, sizeof(int), 1, fileBinarioWrite);
    fwrite(libreria, sizeof(Canzone), dim, fileBinarioWrite);
    fclose(fileBinarioWrite);
}

// Funzione per aggiungere una canzone alla libreria
Canzone *aggiungi_canzone(Canzone *libreria, int *dim, const char *titolo, const char *autore) {
    // Incrementiamo la dimensione
    (*dim)++;
    Canzone *temp = realloc(libreria, sizeof(Canzone) * (*dim));
    if (temp == NULL) {
        printf("Errore di allocazione.\n");
        free(libreria); // Libera la memoria originale in caso di errore
        exit(1);
    }
    libreria = temp;

    // Aggiungiamo la nuova canzone
    strncpy(libreria[*dim - 1].titolo, titolo, sizeof(libreria[*dim - 1].titolo));
    strncpy(libreria[*dim - 1].autore, autore, sizeof(libreria[*dim - 1].autore));

    return libreria;
}

// Funzione per stampare la libreria
void stampa_libreria(Canzone *libreria, int dim) {
    for (int i = 0; i < dim; ++i) {
        printf("%s - %s\n", libreria[i].titolo, libreria[i].autore);
    }
}

int main(void) {
    int dimensione = 0;
    Canzone *libreria = NULL;

    // Controlliamo se esiste il file e carichiamo la libreria
    if (file_esiste(filename)) {
        libreria = leggi_libreria(filename, &dimensione);
    } else {
        // Inizializziamo una libreria vuota
        libreria = malloc(sizeof(Canzone) * dimensione);
        if (libreria == NULL) {
            printf("Errore di allocazione.\n");
            free(libreria);
            return 1;
        }
    }

    // Aggiunta di una canzone (esempio)
    libreria = aggiungi_canzone(libreria, &dimensione, "Azzurro", "Celentano");

    // Stampiamo la libreria
    stampa_libreria(libreria, dimensione);

    // Salviamo la libreria su file
    salva_libreria(filename, libreria, dimensione);

    // Liberiamo la memoria
    free(libreria);

    return 0;
}