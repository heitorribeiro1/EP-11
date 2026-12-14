#include <stdlib.h>
#include "queue.h"

struct queue_node {
    int senha;
    QueueNode *proximo;
};

struct queue {
    QueueNode *primeiro;
    QueueNode *ultimo;
    int tamanho;
};

Queue *q_create(void) {
    Queue *fila = malloc(sizeof(Queue));
    fila->primeiro = NULL;
    fila->ultimo = NULL;
    fila->tamanho = 0;
    return fila;
}

void q_enqueue(Queue *fila, int senha) {
    QueueNode *novo = malloc(sizeof(QueueNode));
    novo->senha = senha;
    novo->proximo = NULL;
    if (fila->ultimo == NULL)
        fila->primeiro = novo;
    else
        fila->ultimo->proximo = novo;
    fila->ultimo = novo;
    fila->tamanho++;
}

int q_dequeue(Queue *fila) {
    QueueNode *removido = fila->primeiro;
    int senha = removido->senha;
    fila->primeiro = removido->proximo;
    if (fila->primeiro == NULL)
        fila->ultimo = NULL;
    free(removido);
    fila->tamanho--;
    return senha;
}

int q_size(Queue *fila) {
    return fila->tamanho;
}

void q_free(Queue *fila) {
    while (fila->tamanho > 0)
        q_dequeue(fila);
    free(fila);
}
