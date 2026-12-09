#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "alunos.h"

#define ARQUIVO_DADOS "alunos.dat"

/* ---------- Leitura segura da entrada (fgets em vez de scanf) ---------- */

static int ler_linha(const char *mensagem, char *destino, size_t tamanho) {
    printf("%s", mensagem);
    fflush(stdout);
    if (fgets(destino, (int)tamanho, stdin) == NULL) return -1;
    size_t n = strcspn(destino, "\n");
    if (destino[n] == '\n') {
        destino[n] = '\0';
    } else {
        int c; /* descarta o excesso se a linha for maior que o buffer */
        while ((c = getchar()) != '\n' && c != EOF) {}
    }
    return 0;
}

static int ler_inteiro(const char *mensagem, int *valor) {
    char buffer[32];
    char *fim;
    for (;;) {
        if (ler_linha(mensagem, buffer, sizeof buffer) != 0) return -1;
        long n = strtol(buffer, &fim, 10);
        if (fim != buffer && *fim == '\0' && n > 0 && n < 1000000) {
            *valor = (int)n;
            return 0;
        }
        printf("  Valor invalido. Digite um numero inteiro positivo.\n");
    }
}

static int ler_nota(const char *mensagem, float *valor) {
    char buffer[32];
    char *fim;
    for (;;) {
        if (ler_linha(mensagem, buffer, sizeof buffer) != 0) return -1;
        for (char *p = buffer; *p; p++) if (*p == ',') *p = '.'; /* aceita 7,5 */
        float n = strtof(buffer, &fim);
        if (fim != buffer && *fim == '\0' && n >= 0.0f && n <= 10.0f) {
            *valor = n;
            return 0;
        }
        printf("  Nota invalida. Digite um valor entre 0 e 10.\n");
    }
}

/* ---------- Telas ---------- */

static void imprimir_cabecalho(void) {
    printf("\n%-10s %-30s %6s %6s %6s %7s  %s\n", "Matricula", "Nome", "N1", "N2", "N3", "Media", "Situacao");
    printf("------------------------------------------------------------------------------------\n");
}

static void imprimir_aluno(const Aluno *a) {
    printf("%-10d %-30.30s %6.1f %6.1f %6.1f %7.2f  %s\n", a->matricula, a->nome, a->notas[0],
           a->notas[1], a->notas[2], aluno_media(a), aluno_situacao(a));
}

static void listar(ListaAlunos *lista, int ordenar_por_media) {
    if (lista->tamanho == 0) {
        printf("Nenhum aluno cadastrado.\n");
        return;
    }
    if (ordenar_por_media) lista_ordenar_por_media(lista);
    else lista_ordenar_por_nome(lista);
    imprimir_cabecalho();
    for (size_t i = 0; i < lista->tamanho; i++) imprimir_aluno(&lista->itens[i]);
}

static void cadastrar(ListaAlunos *lista) {
    Aluno a;
    memset(&a, 0, sizeof a);
    if (ler_inteiro("Matricula: ", &a.matricula) != 0) return;
    if (lista_buscar(lista, a.matricula) != -1) {
        printf("Ja existe um aluno com essa matricula.\n");
        return;
    }
    do {
        if (ler_linha("Nome: ", a.nome, sizeof a.nome) != 0) return;
    } while (a.nome[0] == '\0');
    for (int i = 0; i < NUM_NOTAS; i++) {
        char msg[24];
        snprintf(msg, sizeof msg, "Nota %d: ", i + 1);
        if (ler_nota(msg, &a.notas[i]) != 0) return;
    }
    int r = lista_adicionar(lista, &a);
    if (r == 0) printf("Aluno cadastrado! Media: %.2f (%s)\n", aluno_media(&a), aluno_situacao(&a));
    else printf("Erro ao cadastrar (codigo %d).\n", r);
}

static void buscar(const ListaAlunos *lista) {
    int matricula;
    if (ler_inteiro("Matricula: ", &matricula) != 0) return;
    int i = lista_buscar(lista, matricula);
    if (i == -1) {
        printf("Aluno nao encontrado.\n");
        return;
    }
    imprimir_cabecalho();
    imprimir_aluno(&lista->itens[i]);
}

static void editar_notas(ListaAlunos *lista) {
    int matricula;
    if (ler_inteiro("Matricula: ", &matricula) != 0) return;
    int i = lista_buscar(lista, matricula);
    if (i == -1) {
        printf("Aluno nao encontrado.\n");
        return;
    }
    for (int n = 0; n < NUM_NOTAS; n++) {
        char msg[40];
        snprintf(msg, sizeof msg, "Nova nota %d (atual %.1f): ", n + 1, lista->itens[i].notas[n]);
        if (ler_nota(msg, &lista->itens[i].notas[n]) != 0) return;
    }
    printf("Notas atualizadas! Nova media: %.2f\n", aluno_media(&lista->itens[i]));
}

static void remover(ListaAlunos *lista) {
    int matricula;
    if (ler_inteiro("Matricula: ", &matricula) != 0) return;
    if (lista_remover(lista, matricula) == 0) printf("Aluno removido.\n");
    else printf("Aluno nao encontrado.\n");
}

static void estatisticas(const ListaAlunos *lista) {
    if (lista->tamanho == 0) {
        printf("Nenhum aluno cadastrado.\n");
        return;
    }
    int aprovados = 0, recuperacao = 0, reprovados = 0;
    float soma = 0.0f;
    const Aluno *melhor = &lista->itens[0];
    for (size_t i = 0; i < lista->tamanho; i++) {
        const Aluno *a = &lista->itens[i];
        float m = aluno_media(a);
        soma += m;
        if (m > aluno_media(melhor)) melhor = a;
        if (m >= MEDIA_APROVACAO) aprovados++;
        else if (m >= 5.0f) recuperacao++;
        else reprovados++;
    }
    printf("\nTotal de alunos: %zu\n", lista->tamanho);
    printf("Media da turma:  %.2f\n", soma / (float)lista->tamanho);
    printf("Aprovados: %d | Recuperacao: %d | Reprovados: %d\n", aprovados, recuperacao, reprovados);
    printf("Melhor aluno:    %s (%.2f)\n", melhor->nome, aluno_media(melhor));
}

int main(void) {
    ListaAlunos lista;
    lista_iniciar(&lista);
    if (lista_carregar(&lista, ARQUIVO_DADOS) == 0) {
        printf("%zu aluno(s) carregado(s) de %s\n", lista.tamanho, ARQUIVO_DADOS);
    }

    int opcao = -1;
    while (opcao != 0) {
        printf("\n======= CADASTRO DE ALUNOS =======\n");
        printf(" 1. Cadastrar aluno\n");
        printf(" 2. Listar por nome\n");
        printf(" 3. Ranking por media\n");
        printf(" 4. Buscar por matricula\n");
        printf(" 5. Editar notas\n");
        printf(" 6. Remover aluno\n");
        printf(" 7. Estatisticas da turma\n");
        printf(" 0. Salvar e sair\n");
        printf("==================================\n");

        char buffer[16];
        if (ler_linha("Opcao: ", buffer, sizeof buffer) != 0) break; /* EOF */
        opcao = (buffer[0] >= '0' && buffer[0] <= '9' && buffer[1] == '\0') ? buffer[0] - '0' : -1;

        switch (opcao) {
            case 1: cadastrar(&lista); break;
            case 2: listar(&lista, 0); break;
            case 3: listar(&lista, 1); break;
            case 4: buscar(&lista); break;
            case 5: editar_notas(&lista); break;
            case 6: remover(&lista); break;
            case 7: estatisticas(&lista); break;
            case 0: break;
            default: printf("Opcao invalida.\n");
        }
    }

    if (lista_salvar(&lista, ARQUIVO_DADOS) == 0) printf("Dados salvos em %s. Ate logo!\n", ARQUIVO_DADOS);
    else printf("Erro ao salvar os dados.\n");
    lista_liberar(&lista);
    return 0;
}
