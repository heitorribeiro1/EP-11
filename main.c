#include <stdio.h>
#include "queue.h"

#define CHECKOUTS 3

static int caixa_mais_curto(Queue *filas[], int aberto[]) {
    int melhor = -1;
    for (int i = 0; i < CHECKOUTS; i++) {
        if (!aberto[i]) continue;
        if (melhor == -1 || q_size(filas[i]) < q_size(filas[melhor]))
            melhor = i;
    }
    return melhor;
}

int main(void) {
    FILE *arquivo = fopen("events.txt", "r");
    if (arquivo == NULL) {
        fprintf(stderr, "Erro: não foi possível abrir events.txt\n");
        return 1;
    }

    Queue *filas[CHECKOUTS];
    int aberto[CHECKOUTS];
    for (int i = 0; i < CHECKOUTS; i++) {
        filas[i] = q_create();
        aberto[i] = 1;
    }

    char evento;
    while (fscanf(arquivo, " %c", &evento) == 1) {
        if (evento == 'C') {
            int senha;
            fscanf(arquivo, "%d", &senha);
            int caixa = caixa_mais_curto(filas, aberto);
            q_enqueue(filas[caixa], senha);
            printf("Cliente %d -> caixa %d\n", senha, caixa);
        } else if (evento == 'A') {
            for (int i = 0; i < CHECKOUTS; i++) {
                if (!aberto[i]) continue;
                if (q_size(filas[i]) == 0)
                    printf("Caixa %d sem clientes\n", i);
                else
                    printf("Caixa %d atende %d\n", i, q_dequeue(filas[i]));
            }
        } else if (evento == 'F') {
            int fechado;
            fscanf(arquivo, "%d", &fechado);
            aberto[fechado] = 0;
            printf("Caixa %d fechado\n", fechado);
            while (q_size(filas[fechado]) > 0) {
                int senha = q_dequeue(filas[fechado]);
                int caixa = caixa_mais_curto(filas, aberto);
                q_enqueue(filas[caixa], senha);
                printf("Cliente %d -> caixa %d\n", senha, caixa);
            }
        }
    }
    fclose(arquivo);

    printf("Situação final\n");
    for (int i = 0; i < CHECKOUTS; i++) {
        if (!aberto[i]) {
            printf("Caixa %d: fechado\n", i);
        } else if (q_size(filas[i]) == 0) {
            printf("Caixa %d: vazio\n", i);
        } else {
            printf("Caixa %d:", i);
            int quantidade = q_size(filas[i]);
            for (int k = 0; k < quantidade; k++) {
                int senha = q_dequeue(filas[i]);
                printf(" %d", senha);
                q_enqueue(filas[i], senha);
            }
            printf("\n");
        }
    }

    for (int i = 0; i < CHECKOUTS; i++)
        q_free(filas[i]);
    return 0;
}
