#ifndef ALUNOS_H
#define ALUNOS_H

#include <stddef.h>

#define TAM_NOME 60
#define NUM_NOTAS 3
#define MEDIA_APROVACAO 7.0f

typedef struct {
    int matricula;
    char nome[TAM_NOME];
    float notas[NUM_NOTAS];
} Aluno;

/* Lista dinâmica: cresce automaticamente com realloc. */
typedef struct {
    Aluno *itens;
    size_t tamanho;
    size_t capacidade;
} ListaAlunos;

void lista_iniciar(ListaAlunos *lista);
void lista_liberar(ListaAlunos *lista);

/* Retorna 0 em sucesso, -1 se a matrícula já existir, -2 se faltar memória. */
int lista_adicionar(ListaAlunos *lista, const Aluno *aluno);

/* Retorna o índice do aluno ou -1 se não encontrado. */
int lista_buscar(const ListaAlunos *lista, int matricula);

/* Retorna 0 se removeu, -1 se não encontrou. */
int lista_remover(ListaAlunos *lista, int matricula);

float aluno_media(const Aluno *aluno);
const char *aluno_situacao(const Aluno *aluno);

void lista_ordenar_por_media(ListaAlunos *lista);
void lista_ordenar_por_nome(ListaAlunos *lista);

/* Persistência em arquivo binário. Retornam 0 em sucesso. */
int lista_salvar(const ListaAlunos *lista, const char *caminho);
int lista_carregar(ListaAlunos *lista, const char *caminho);

#endif
