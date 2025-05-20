#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <strings.h>

#include "utils.h"

TArb rootTree = NULL; 

void task1(FILE *fin, FILE *fout, TArb *root, int afisare) {
    int n;
    fscanf(fin, "%d", &n);

    THeap* minHeap = AlocaHeap(n);

    for (int i = 0; i < n; i++) {
        int frequency;
        char buffer[64];
        fscanf(fin, "%d %s", &frequency, buffer);

        TArb node = malloc(sizeof(Node));
        node->frequency = frequency;
        node->name = malloc(strlen(buffer) + 1);
        strcpy(node->name, buffer);
        node->left = node->right = NULL;

        InserareMinHeap(minHeap, node);
    }

    while (minHeap->nrElem > 1) {
        TArb s1 = ExtrageMinHeap(minHeap);
        TArb s2 = ExtrageMinHeap(minHeap);

        TArb newNode = malloc(sizeof(Node));
        newNode->frequency = s1->frequency + s2->frequency;

        if (Compare(s1, s2) < 0) {
            newNode->name = malloc(strlen(s1->name) + strlen(s2->name) + 1);
            strcpy(newNode->name, s1->name);
            strcat(newNode->name, s2->name);
            newNode->left = s1;
            newNode->right = s2;
        } else {
            newNode->name = malloc(strlen(s2->name) + strlen(s1->name) + 1);
            strcpy(newNode->name, s2->name);
            strcat(newNode->name, s1->name);
            newNode->left = s2;
            newNode->right = s1;
        }

        InserareMinHeap(minHeap, newNode);
    }

    TArb arb = ExtrageMinHeap(minHeap);

    *root = arb;
    if (afisare)
        AfisarePeNiveluri(arb, fout);
    DistrugeHeap(&minHeap);
}

void task2(FILE *in, FILE *out, TArb root) { 
    if (!root) {
        fprintf(stderr, "Eroare: arbore nul\n");
        return;
    }
    int n;
    fscanf(in, "%d", &n);

    char buffer[1005]; 

    for (int i = 0; i < n; i++) {
        fscanf(in, "%s", buffer);
        decodePath(buffer, root, out);
    }
}

void task3(FILE *in, FILE *out, TArb root) {
    if (!root) {
        fprintf(stderr, "Eroare: arbore nul\n");
        return;
    }

    int n;
    fscanf(in, "%d", &n);

    char nume[100];
    char path[1005], result[1005];
    for (int i = 0; i < n; i++) {
        fscanf(in, "%s", nume);
        if (cautaCodificare(root, nume, path, 0, result)) {
            fprintf(out, "%s", result);
        } else {
            fprintf(stderr, "Satelitul %s nu a fost găsit în arbore!\n", nume);
        }
    }

    fprintf(out, "\n");
}

void task4(FILE *in, FILE *out, TArb root) {
    if (!root) {
        fprintf(stderr, "Eroare: arbore nul\n");
        return;
    }

    int n;
    fscanf(in, "%d", &n);

    char **targets = malloc(n * sizeof(char *));
    for (int i = 0; i < n; i++) {
        char buffer[100];
        fscanf(in, "%s", buffer);
        targets[i] = malloc(strlen(buffer) + 1);
        strcpy(targets[i], buffer);
    }

    int count = 0;
    TArb lca = gasesteLCA(root, targets, n, &count);

    if (lca && count > 0)
        fprintf(out, "%s\n", lca->name);
    else
        fprintf(out, "Niciun nod comun găsit.\n");

    for (int i = 0; i < n; i++)
        free(targets[i]);
    free(targets);
}


void task5(FILE *in, FILE *out) {
    // TODO: implementare cerința 5
    fprintf(out, "Am rezolvat cerinta 5\n");
}


int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s [-c1|-c2|-c3|-c4|-c5] [input_file] [output_file]\n", argv[0]);
        return 1;
    }

    char *task = argv[1];
    char *input_filename = argv[2];
    char *output_filename = argv[3];

    FILE *fin = fopen(input_filename, "r");
    if (!fin) {
        perror("Eroare la deschiderea fișierului de intrare");
        return 1;
    }

    FILE *fout = fopen(output_filename, "w");
    if (!fout) {
        perror("Eroare la deschiderea fișierului de ieșire");
        fclose(fin);
        return 1;
    }

    TArb root = NULL;


    if (strcmp(task, "-c1") == 0) {
        task1(fin, fout, &root, 1);
    } else if (strcmp(task, "-c2") == 0) {
        task1(fin, fout, &root, 0);  
        task2(fin, fout, root);
    } else if (strcmp(task, "-c3") == 0) {
        task1(fin, fout, &root, 0); 
        task3(fin, fout, root);
    } else if (strcmp(task, "-c4") == 0) {
        task1(fin, fout, &root, 0); 
        task4(fin, fout, root);
    }   

    /* else if (strcmp(task, "-c5") == 0) {
        cerinta5(in, out);
    } else {
        fprintf(stderr, "Opțiune invalidă: %s\n", task);
        fclose(in);
        fclose(out);
        return 1;
    }  */

    if (root)
        DistrugeArbore(root);


    fclose(fin);
    fclose(fout);
    return 0;
}
