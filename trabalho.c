#include <stdio.h>
#include <stdlib.h>

/* ============================
   ESTRUTURA DE UM PROCESSO
   ============================ */
typedef struct {
    int id;              // Identificador do processo
    int tempoChegada;    // Momento em que o processo chega
    int duracao;         // Tempo total de CPU necessário (burst)
    int prioridade;      // Menor valor = maior prioridade

    // Variáveis internas para o algoritmo
    int restante;        // Tempo restante para finalizar
    int inicio;          // Primeiro instante de execução
    int termino;         // Momento em que termina
    int turnaround;      // Turnaround time
    int espera;          // Waiting time
    int resposta;        // Response time
} Processo;

/* ============================
   FUNÇÃO PARA IMPRIMIR A TABELA DE RESULTADOS
   ============================ */
void imprimirTabela(Processo processos[], int n) {

    float somaEspera = 0, somaTurnaround = 0, somaResposta = 0;
    int tempoTotal = 0;

    printf("\nID | Chegada | Duracao | Termino | Turnaround | Espera | Resposta\n");
    printf("--------------------------------------------------------------------\n");

    for(int i = 0; i < n; i++) {
        printf("P%d |    %d    |   %d   |    %d    |     %d      |    %d    |    %d\n",
               processos[i].id, processos[i].tempoChegada, processos[i].duracao, processos[i].termino,
               processos[i].turnaround, processos[i].espera, processos[i].resposta);

        somaEspera += processos[i].espera;
        somaTurnaround += processos[i].turnaround;
        somaResposta += processos[i].resposta;

        if(processos[i].termino > tempoTotal)
            tempoTotal = processos[i].termino;
    }

    printf("\nMédias:\n");
    printf("Espera média: %.2f\n", somaEspera/n);
    printf("Turnaround médio: %.2f\n", somaTurnaround/n);
    printf("Resposta média: %.2f\n", somaResposta/n);
    printf("Throughput: %.2f processos/unidade de tempo\n", (float)n/tempoTotal);
}

/* ============================
   FCFS - Primeiro a Chegar, Primeiro a Sair
   ============================ */
void fcfs(Processo processos[], int n) {

    int tempo = 0;

    printf("\nOrdem de execução (FCFS):\n");

    for(int i = 0; i < n; i++) {

        if(tempo < processos[i].tempoChegada)
            tempo = processos[i].tempoChegada;

        processos[i].inicio = tempo;
        processos[i].resposta = processos[i].inicio - processos[i].tempoChegada;

        printf("%d -> %d : P%d\n", tempo, tempo + processos[i].duracao, processos[i].id);

        tempo += processos[i].duracao;

        processos[i].termino = tempo;
        processos[i].turnaround = processos[i].termino - processos[i].tempoChegada;
        processos[i].espera = processos[i].turnaround - processos[i].duracao;
    }

    imprimirTabela(processos, n);
}

/* ============================
   ROUND-ROBIN
   ============================ */
void roundRobin(Processo processos[], int n, int quantum) {

    int tempo = 0, concluídos = 0;
    int fila[200], ini = 0, fim = 0;
    int entrou[100] = {0};

    printf("\nOrdem de execução (Round-Robin - Gantt):\n");

    // Adiciona processos que chegam no tempo 0
    for(int i = 0; i < n; i++){
        if(processos[i].tempoChegada == 0){
            fila[fim++] = i;
            entrou[i] = 1;
        }
    }

    while(concluídos < n){

        if(ini == fim){
            printf("%d - CPU ociosa\n", tempo);
            tempo++;
            for(int i = 0; i < n; i++){
                if(!entrou[i] && processos[i].tempoChegada <= tempo){
                    fila[fim++] = i;
                    entrou[i] = 1;
                }
            }
            continue;
        }

        int i = fila[ini++];
        int exec = (processos[i].restante > quantum) ? quantum : processos[i].restante;

        printf("%d -> %d : P%d\n", tempo, tempo + exec, processos[i].id);

        if(processos[i].restante == processos[i].duracao){
            processos[i].inicio = tempo;
            processos[i].resposta = processos[i].inicio - processos[i].tempoChegada;
        }

        processos[i].restante -= exec;
        tempo += exec;

        // Adiciona novos processos que chegaram
        for(int j = 0; j < n; j++){
            if(!entrou[j] && processos[j].tempoChegada <= tempo){
                fila[fim++] = j;
                entrou[j] = 1;
            }
        }

        if(processos[i].restante > 0){
            fila[fim++] = i;
        } else {
            processos[i].termino = tempo;
            processos[i].turnaround = processos[i].termino - processos[i].tempoChegada;
            processos[i].espera = processos[i].turnaround - processos[i].duracao;
            concluídos++;
        }
    }

    imprimirTabela(processos, n);
}

/* ============================
   PROGRAMA PRINCIPAL
   ============================ */
int main() {

    int n, opcao, quantum;

    printf("Quantidade de processos: ");
    scanf("%d", &n);

    Processo processos[n];

    for(int i = 0; i < n; i++) {
        printf("\nProcesso %d\n", i+1);
        processos[i].id = i+1;

        printf("Tempo de chegada: ");
        scanf("%d", &processos[i].tempoChegada);

        printf("Duracao (burst): ");
        scanf("%d", &processos[i].duracao);

        printf("Prioridade: ");
        scanf("%d", &processos[i].prioridade);

        processos[i].restante = processos[i].duracao;
    }

    printf("\nEscolha o algoritmo:\n");
    printf("1 - FCFS (Primeiro a Chegar, Primeiro a Sair)\n");
    printf("2 - Round-Robin\n");
    printf("Opcao: ");
    scanf("%d", &opcao);

    if(opcao == 1) {
        fcfs(processos, n);
    }
    else if(opcao == 2) {
        printf("Quantum: ");
        scanf("%d", &quantum);
        roundRobin(processos, n, quantum);
    }
    else {
        printf("Opcao inválida.\n");
    }

    return 0;
}
