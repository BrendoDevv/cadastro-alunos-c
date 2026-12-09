#include "alunos.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CAPACIDADE_INICIAL 4

void lista_iniciar(ListaAlunos *lista) {
    lista->itens = NULL;
    lista->tamanho = 0;
    lista->capacidade = 0;
}

void lista_liberar(ListaAlunos *lista) {
    free(lista->itens);
    lista_iniciar(lista);
}

static int garantir_capacidade(ListaAlunos *lista) {
    if (lista->tamanho < lista->capacidade) return 0;
    size_t nova = lista->capacidade ? lista->capacidade * 2 : CAPACIDADE_INICIAL;
    Aluno *novos = realloc(lista->itens, nova * sizeof(Aluno));
    if (novos == NULL) return -1;
    lista->itens = novos;
    lista->capacidade = nova;
    return 0;
}

int lista_buscar(const ListaAlunos *lista, int matricula) {
    for (size_t i = 0; i < lista->tamanho; i++) {
        if (lista->itens[i].matricula == matricula) return (int)i;
    }
    return -1;
}

int lista_adicionar(ListaAlunos *lista, const Aluno *aluno) {
    if (lista_buscar(lista, aluno->matricula) != -1) return -1;
    if (garantir_capacidade(lista) != 0) return -2;
    lista->itens[lista->tamanho++] = *aluno;
    return 0;
}

int lista_remover(ListaAlunos *lista, int matricula) {
    int i = lista_buscar(lista, matricula);
    if (i == -1) return -1;
    /* Desloca os elementos seguintes uma posição para trás */
    memmove(&lista->itens[i], &lista->itens[i + 1],
            (lista->tamanho - (size_t)i - 1) * sizeof(Aluno));
    lista->tamanho--;
    return 0;
}

float aluno_media(const Aluno *aluno) {
    float soma = 0.0f;
    for (int i = 0; i < NUM_NOTAS; i++) soma += aluno->notas[i];
    return soma / NUM_NOTAS;
}

const char *aluno_situacao(const Aluno *aluno) {
    float media = aluno_media(aluno);
    if (media >= MEDIA_APROVACAO) return "Aprovado";
    if (media >= 5.0f) return "Recuperacao";
    return "Reprovado";
}

static int comparar_media(const void *a, const void *b) {
    float ma = aluno_media((const Aluno *)a);
    float mb = aluno_media((const Aluno *)b);
    return (mb > ma) - (mb < ma); /* decrescente */
}

static int comparar_nome(const void *a, const void *b) {
    const char *na = ((const Aluno *)a)->nome;
    const char *nb = ((const Aluno *)b)->nome;
    while (*na && *nb) {
        int diff = tolower((unsigned char)*na) - tolower((unsigned char)*nb);
        if (diff != 0) return diff;
        na++;
        nb++;
    }
    return tolower((unsigned char)*na) - tolower((unsigned char)*nb);
}

void lista_ordenar_por_media(ListaAlunos *lista) {
    if (lista->tamanho > 1) qsort(lista->itens, lista->tamanho, sizeof(Aluno), comparar_media);
}

void lista_ordenar_por_nome(ListaAlunos *lista) {
    if (lista->tamanho > 1) qsort(lista->itens, lista->tamanho, sizeof(Aluno), comparar_nome);
}

int lista_salvar(const ListaAlunos *lista, const char *caminho) {
    FILE *arquivo = fopen(caminho, "wb");
    if (arquivo == NULL) return -1;
    int ok = fwrite(&lista->tamanho, sizeof(size_t), 1, arquivo) == 1 &&
             fwrite(lista->itens, sizeof(Aluno), lista->tamanho, arquivo) == lista->tamanho;
    fclose(arquivo);
    return ok ? 0 : -1;
}

int lista_carregar(ListaAlunos *lista, const char *caminho) {
    FILE *arquivo = fopen(caminho, "rb");
    if (arquivo == NULL) return -1;
    size_t quantidade = 0;
    int resultado = 0;
    if (fread(&quantidade, sizeof(size_t), 1, arquivo) != 1) {
        resultado = -1;
    } else {
        for (size_t i = 0; i < quantidade; i++) {
            Aluno a;
            if (fread(&a, sizeof(Aluno), 1, arquivo) != 1) { resultado = -1; break; }
            a.nome[TAM_NOME - 1] = '\0'; /* garante string terminada */
            if (lista_adicionar(lista, &a) == -2) { resultado = -1; break; }
        }
    }
    fclose(arquivo);
    return resultado;
}
