#include "utils.h"

THeap* AlocaHeap(int dim) {
    THeap* h = malloc(sizeof(THeap));
    h->vect = malloc(dim * sizeof(TArb));
    h->dim = dim;
    h->nrElem = 0;
    return h;
}

void Swap(TArb *a, TArb *b) {
    TArb temp = *a;
    *a = *b;
    *b = temp;
}

int Compare(TArb a, TArb b) {
    if (a->frequency != b->frequency)
        return a->frequency - b->frequency;
    return strcmp(a->name, b->name);
}

void InserareMinHeap(THeap* h, TArb nod) {
    int i = h->nrElem++;
    h->vect[i] = nod;

    while (i > 0) {
        int p = (i - 1) / 2;
        if (Compare(h->vect[i], h->vect[p]) < 0) {
            Swap(&h->vect[i], &h->vect[p]);
            i = p;
        } else break;
    }
}

TArb ExtrageMinHeap(THeap *h) {
    if (h->nrElem == 0) return NULL;
    TArb min = h->vect[0];
    h->vect[0] = h->vect[--h->nrElem];

    int i = 0;
    while (1) {
        int l = 2 * i + 1;
        int r = 2 * i + 2;
        int smallest = i;

        if (l < h->nrElem && Compare(h->vect[l], h->vect[smallest]) < 0)
            smallest = l;
        if (r < h->nrElem && Compare(h->vect[r], h->vect[smallest]) < 0)
            smallest = r;

        if (smallest != i) {
            Swap(&h->vect[i], &h->vect[smallest]);
            i = smallest;
        } else break;
    }

    return min;
}

void AfisarePeNiveluri(TArb root, FILE *fout) {
    if (!root) return;

    TArb *queue = malloc(100 * sizeof(TArb)); 
    int front = 0, rear = 0;

    queue[rear++] = root;

    while (front < rear) {
        int level_size = rear - front;
        for (int i = 0; i < level_size; i++) {
            TArb node = queue[front++];
            fprintf(fout, "%d-%s ", node->frequency, node->name);
            if (node->left) queue[rear++] = node->left;
            if (node->right) queue[rear++] = node->right;
        }
        fprintf(fout, "\n");
    }

    free(queue);
}


void DistrugeHeap(THeap **h) {
    free((*h)->vect);
    free(*h);
    *h = NULL;
}

void DistrugeArbore(TArb root) {
    if (!root) return;
    DistrugeArbore(root->left);
    DistrugeArbore(root->right);
    free(root->name);
    free(root);
}

void decodePath(const char *path, TArb root, FILE *out) {
    TArb current = root;

    for (int i = 0; path[i] != '\0'; i++) {
        if (path[i] == '0') {
            current = current->left;
        } else if (path[i] == '1') {
            current = current->right;
        }

        if (current->left == NULL && current->right == NULL) {
            fprintf(out, "%s ", current->name);
            current = root;  
        }
    }

    fprintf(out, "\n");
}

int cautaCodificare(TArb node, const char *target, char *path, int depth, char *result) {
    if (!node)
        return 0;

    if (strcmp(node->name, target) == 0 && !node->left && !node->right) {
        path[depth] = '\0';
        strcpy(result, path);
        return 1;
    }

    path[depth] = '0';
    if (cautaCodificare(node->left, target, path, depth + 1, result))
        return 1;

    path[depth] = '1';
    if (cautaCodificare(node->right, target, path, depth + 1, result))
        return 1;

    return 0;
}

int esteInLista(const char *nume, char **lista, int n) {
    for (int i = 0; i < n; i++) {
        if (strcmp(nume, lista[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

TArb gasesteLCA(TArb root, char **targets, int n, int *count) {
    if (!root)
        return NULL;

    int esteTarget = (root->left == NULL && root->right == NULL && esteInLista(root->name, targets, n));
    TArb st = gasesteLCA(root->left, targets, n, count);
    TArb dr = gasesteLCA(root->right, targets, n, count);

    if (esteTarget) {
        (*count)++;
        return root;
    }

    if (st && dr)
        return root;

    return st ? st : dr;
}

















