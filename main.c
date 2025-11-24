/*
  jogo_pecas.c
  Gerenciamento de fila circular de peças e pilha de reserva
  Autor: (seu nome)
  Data: 2025

  Funcionalidades:
  - Fila circular fixa (QUEUE_CAP = 5)
  - Pilha de reserva (STACK_CAP = 3)
  - Gerar peças aleatórias (I, O, T, L) com ID único
  - Jogar peça (dequeue -> removida do jogo, gera nova peça)
  - Reservar peça (move da frente da fila para topo da pilha, se houver espaço; gera nova peça)
  - Usar peça reservada (pop da pilha -> removida do jogo)
  - Trocar peça da frente da fila com o topo da pilha (swap)
  - Troca múltipla: trocar os 3 primeiros da fila com as 3 da pilha (se ambos tiverem >=3)
  - Exibir estado atual (fila e pilha)
*/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

#define QUEUE_CAP 5
#define STACK_CAP 3

typedef struct {
    char nome; /* 'I', 'O', 'T', 'L' */
    int id;    /* id único crescente */
} Peca;

/* --- Estrutura da fila circular --- */
typedef struct {
    Peca dados[QUEUE_CAP];
    int head;  /* índice do elemento na frente */
    int tail;  /* índice do próximo lugar livre no final */
    int count; /* número de elementos atuais */
} Fila;

/* --- Estrutura da pilha --- */
typedef struct {
    Peca dados[STACK_CAP];
    int top; /* índice do próximo local livre (LIFO). top == 0 => vazio */
} Pilha;

/* Variáveis globais de controle de ID */
int proximo_id = 0;

/* --- Protótipos --- */
Peca gerarPeca();
void inicializarFila(Fila *f);
void inicializarPilha(Pilha *p);
int filaEstaVazia(Fila *f);
int filaEstaCheia(Fila *f);
int pilhaEstaVazia(Pilha *p);
int pilhaEstaCheia(Pilha *p);
void enfileirar(Fila *f, Peca p);
Peca desenfileirar(Fila *f);
void empilhar(Pilha *p, Peca q);
Peca desempilhar(Pilha *p);
void mostrarEstado(Fila *f, Pilha *p);
void preencherFilaInicial(Fila *f);
void opcaoJogarPeca(Fila *f);
void opcaoReservarPeca(Fila *f, Pilha *p);
void opcaoUsarPecaReservada(Pilha *p);
void trocarFrenteTopo(Fila *f, Pilha *p);
void trocaTres(Fila *f, Pilha *p);
void limparBufferStdin();

/* --- Implementações --- */

/* Gera aleatoriamente uma peça ('I','O','T','L') com id único */
Peca gerarPeca() {
    Peca p;
    int r = rand() % 4;
    switch (r) {
        case 0: p.nome = 'I'; break;
        case 1: p.nome = 'O'; break;
        case 2: p.nome = 'T'; break;
        default: p.nome = 'L'; break;
    }
    p.id = proximo_id++;
    return p;
}

/* Inicializa fila vazia */
void inicializarFila(Fila *f) {
    f->head = 0;
    f->tail = 0;
    f->count = 0;
}

/* Inicializa pilha vazia */
void inicializarPilha(Pilha *p) {
    p->top = 0; /* top = 0 significa vazia */
}

/* Verificadores */
int filaEstaVazia(Fila *f) { return f->count == 0; }
int filaEstaCheia(Fila *f)  { return f->count == QUEUE_CAP; }
int pilhaEstaVazia(Pilha *p) { return p->top == 0; }
int pilhaEstaCheia(Pilha *p)  { return p->top == STACK_CAP; }

/* Enfileira em fila circular (assume que há espaço) */
void enfileirar(Fila *f, Peca p) {
    if (filaEstaCheia(f)) {
        fprintf(stderr, "Erro: tentativa de enfileirar em fila cheia\n");
        return;
    }
    f->dados[f->tail] = p;
    f->tail = (f->tail + 1) % QUEUE_CAP;
    f->count++;
}

/* Desenfileira a peça da frente (assume não vazia) */
Peca desenfileirar(Fila *f) {
    Peca vazio;
    vazio.nome = '?'; vazio.id = -1;
    if (filaEstaVazia(f)) {
        fprintf(stderr, "Erro: tentativa de desenfileirar de fila vazia\n");
        return vazio;
    }
    Peca ret = f->dados[f->head];
    f->head = (f->head + 1) % QUEUE_CAP;
    f->count--;
    return ret;
}

/* Empilha (assume espaço) */
void empilhar(Pilha *p, Peca q) {
    if (pilhaEstaCheia(p)) {
        fprintf(stderr, "Erro: tentativa de empilhar em pilha cheia\n");
        return;
    }
    p->dados[p->top] = q;
    p->top++;
}

/* Desempilha (assume não vazia) */
Peca desempilhar(Pilha *p) {
    Peca vazio; vazio.nome = '?'; vazio.id = -1;
    if (pilhaEstaVazia(p)) {
        fprintf(stderr, "Erro: tentativa de desempilhar de pilha vazia\n");
        return vazio;
    }
    p->top--;
    return p->dados[p->top];
}

/* Preenche fila inicialmente até capacity com peças geradas */
void preencherFilaInicial(Fila *f) {
    while (!filaEstaCheia(f)) {
        Peca p = gerarPeca();
        enfileirar(f, p);
    }
}

/* Exibe estado atual da fila e da pilha de maneira legível */
void mostrarEstado(Fila *f, Pilha *p) {
    printf("\nEstado atual:\n\n");

    /* Mostrar fila */
    printf("Fila de peças\t");
    if (filaEstaVazia(f)) {
        printf("(vazia)\n");
    } else {
        int idx = f->head;
        for (int i = 0; i < f->count; ++i) {
            Peca pc = f->dados[idx];
            printf("[%c %d] ", pc.nome, pc.id);
            idx = (idx + 1) % QUEUE_CAP;
        }
        printf("\n");
    }

    /* Mostrar pilha (topo -> base) */
    printf("Pilha de reserva\t(Topo -> base): ");
    if (pilhaEstaVazia(p)) {
        printf("(vazia)\n");
    } else {
        for (int i = p->top - 1; i >= 0; --i) {
            Peca pc = p->dados[i];
            printf("[%c %d] ", pc.nome, pc.id);
        }
        printf("\n");
    }

    printf("\n");
}

/* Ação 1: Jogar peça da frente (desenfileirar e descartar). Gera nova peça para manter fila cheia */
void opcaoJogarPeca(Fila *f) {
    if (filaEstaVazia(f)) {
        printf("A fila está vazia. Nenhuma peça para jogar.\n");
        return;
    }
    Peca jogada = desenfileirar(f);
    printf("Ação: jogou peça da frente: [%c %d]\n", jogada.nome, jogada.id);

    /* Gerar nova peça para manter fila cheia (quando possível) */
    Peca nova = gerarPeca();
    enfileirar(f, nova);
    printf("Nova peça gerada: [%c %d] e adicionada ao final da fila.\n", nova.nome, nova.id);
}

/* Ação 2: Enviar peça da frente da fila para topo da pilha (reservar) */
void opcaoReservarPeca(Fila *f, Pilha *p) {
    if (filaEstaVazia(f)) {
        printf("A fila está vazia. Nenhuma peça para reservar.\n");
        return;
    }
    if (pilhaEstaCheia(p)) {
        printf("A pilha de reserva está cheia. Não foi possível reservar a peça.\n");
        return;
    }
    Peca mover = desenfileirar(f);
    empilhar(p, mover);
    printf("Ação: peça enviada para pilha de reserva: [%c %d]\n", mover.nome, mover.id);

    /* Gerar nova peça para manter fila cheia (quando possível) */
    Peca nova = gerarPeca();
    enfileirar(f, nova);
    printf("Nova peça gerada: [%c %d] e adicionada ao final da fila.\n", nova.nome, nova.id);
}

/* Ação 3: Usar peça reservada (remover topo da pilha e descartar) */
void opcaoUsarPecaReservada(Pilha *p) {
    if (pilhaEstaVazia(p)) {
        printf("A pilha de reserva está vazia. Nenhuma peça reservada para usar.\n");
        return;
    }
    Peca usada = desempilhar(p);
    printf("Ação: usou a peça reservada: [%c %d]\n", usada.nome, usada.id);
    /* Não geramos nova peça a partir de usar peça da pilha (especificação). */
}

/* Ação 4: Trocar peça da frente da fila com o topo da pilha (swap, sem remover) */
void trocarFrenteTopo(Fila *f, Pilha *p) {
    if (filaEstaVazia(f)) {
        printf("A fila está vazia. Troca impossível.\n");
        return;
    }
    if (pilhaEstaVazia(p)) {
        printf("A pilha de reserva está vazia. Troca impossível.\n");
        return;
    }
    /* Índice da frente da fila */
    int idxFront = f->head;
    Peca tmp = f->dados[idxFront];
    f->dados[idxFront] = p->dados[p->top - 1];
    p->dados[p->top - 1] = tmp;
    printf("Ação: troca realizada entre a peça da frente da fila e o topo da pilha.\n");
}

/* Ação 5: Trocar os 3 primeiros da fila com as 3 peças da pilha (se ambos tiverem >=3) */
void trocaTres(Fila *f, Pilha *p) {
    if (f->count < 3) {
        printf("A fila não possui 3 peças para a troca múltipla. Operação cancelada.\n");
        return;
    }
    if (p->top < 3) {
        printf("A pilha não possui 3 peças para a troca múltipla. Operação cancelada.\n");
        return;
    }

    /* Pegamos os índices dos 3 primeiros na fila (em ordem: frente -> próximo -> próximo) */
    int idx0 = f->head;
    int idx1 = (f->head + 1) % QUEUE_CAP;
    int idx2 = (f->head + 2) % QUEUE_CAP;

    /* Na pilha, top-1 é o topo, top-2 é o segundo, top-3 é o terceiro */
    /* A troca pedida no enunciado: "alterna as três primeiras peças da fila com as três peças da pilha"
       Interpretamos como: a primeira da fila (frente) troca com topo da pilha,
       segunda da fila troca com segundo da pilha, terceira da fila troca com terceiro da pilha.
       Isto preserva posição relativa. */
    Peca tmp;

    /* fila[0] <-> pilha[top-1] */
    tmp = f->dados[idx0];
    f->dados[idx0] = p->dados[p->top - 1];
    p->dados[p->top - 1] = tmp;

    /* fila[1] <-> pilha[top-2] */
    tmp = f->dados[idx1];
    f->dados[idx1] = p->dados[p->top - 2];
    p->dados[p->top - 2] = tmp;

    /* fila[2] <-> pilha[top-3] */
    tmp = f->dados[idx2];
    f->dados[idx2] = p->dados[p->top - 3];
    p->dados[p->top - 3] = tmp;

    printf("Ação: troca realizada entre os 3 primeiros da fila e as 3 peças do topo da pilha.\n");
}

/* Limpa o buffer stdin (para evitar loops com getchar/scanf) */
void limparBufferStdin() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

/* --- Main: interface de menu --- */
int main() {
    srand((unsigned int) time(NULL));

    Fila fila;
    Pilha pilha;
    inicializarFila(&fila);
    inicializarPilha(&pilha);

    /* Preencher fila inicialmente */
    preencherFilaInicial(&fila);

    int opcao = -1;
    while (1) {
        mostrarEstado(&fila, &pilha);

        printf("Opções disponíveis:\n\n");
        printf("Código\tAção\n");
        printf("1\tJogar peça da frente da fila\n");
        printf("2\tEnviar peça da fila para a pilha de reserva\n");
        printf("3\tUsar peça da pilha de reserva\n");
        printf("4\tTrocar peça da frente da fila com o topo da pilha\n");
        printf("5\tTrocar os 3 primeiros da fila com as 3 peças da pilha\n");
        printf("0\tSair\n");
        printf("\nOpção escolhida: ");

        if (scanf("%d", &opcao) != 1) {
            printf("Entrada inválida. Digite um número entre 0 e 5.\n");
            limparBufferStdin();
            continue;
        }

        switch (opcao) {
            case 0:
                printf("Encerrando o programa. Até mais!\n");
                return 0;
            case 1:
                opcaoJogarPeca(&fila);
                break;
            case 2:
                opcaoReservarPeca(&fila, &pilha);
                break;
            case 3:
                opcaoUsarPecaReservada(&pilha);
                break;
            case 4:
                trocarFrenteTopo(&fila, &pilha);
                break;
            case 5:
                trocaTres(&fila, &pilha);
                break;
            default:
                printf("Opção inválida. Tente novamente.\n");
                break;
        }

        /* Pausa curta para melhor leitura (opcional): pressione enter para continuar */
        printf("\nPressione Enter para continuar...");
        limparBufferStdin();
    }

    return 0;
}
