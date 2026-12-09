/* Testes das funções de alunos.c — execute com: make test */
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "../src/alunos.h"

static Aluno criar(int matricula, const char *nome, float n1, float n2, float n3) {
    Aluno a;
    memset(&a, 0, sizeof a);
    a.matricula = matricula;
    strncpy(a.nome, nome, TAM_NOME - 1);
    a.notas[0] = n1;
    a.notas[1] = n2;
    a.notas[2] = n3;
    return a;
}

static void test_media_e_situacao(void) {
    Aluno a = criar(1, "Ana", 8, 7, 9);
    Aluno b = criar(2, "Bruno", 5, 6, 5.5f);
    Aluno c = criar(3, "Caio", 2, 3, 4);
    assert(fabsf(aluno_media(&a) - 8.0f) < 0.001f);
    assert(strcmp(aluno_situacao(&a), "Aprovado") == 0);
    assert(strcmp(aluno_situacao(&b), "Recuperacao") == 0);
    assert(strcmp(aluno_situacao(&c), "Reprovado") == 0);
}

static void test_adicionar_cresce_e_bloqueia_duplicada(void) {
    ListaAlunos lista;
    lista_iniciar(&lista);
    for (int i = 1; i <= 20; i++) {
        Aluno a = criar(i, "Aluno", 7, 7, 7);
        assert(lista_adicionar(&lista, &a) == 0);
    }
    assert(lista.tamanho == 20);
    Aluno dup = criar(5, "Duplicado", 0, 0, 0);
    assert(lista_adicionar(&lista, &dup) == -1);
    lista_liberar(&lista);
}

static void test_buscar_e_remover(void) {
    ListaAlunos lista;
    lista_iniciar(&lista);
    Aluno a = criar(10, "Ana", 7, 7, 7), b = criar(20, "Bia", 8, 8, 8), c = criar(30, "Cris", 9, 9, 9);
    lista_adicionar(&lista, &a);
    lista_adicionar(&lista, &b);
    lista_adicionar(&lista, &c);
    assert(lista_buscar(&lista, 20) == 1);
    assert(lista_remover(&lista, 20) == 0);
    assert(lista_buscar(&lista, 20) == -1);
    assert(lista_buscar(&lista, 30) == 1); /* deslocou corretamente */
    assert(lista_remover(&lista, 99) == -1);
    lista_liberar(&lista);
}

static void test_ordenacao(void) {
    ListaAlunos lista;
    lista_iniciar(&lista);
    Aluno a = criar(1, "carla", 6, 6, 6), b = criar(2, "Bruno", 9, 9, 9), c = criar(3, "ana", 7, 7, 7);
    lista_adicionar(&lista, &a);
    lista_adicionar(&lista, &b);
    lista_adicionar(&lista, &c);
    lista_ordenar_por_media(&lista);
    assert(lista.itens[0].matricula == 2 && lista.itens[2].matricula == 1);
    lista_ordenar_por_nome(&lista);
    assert(strcmp(lista.itens[0].nome, "ana") == 0 && strcmp(lista.itens[2].nome, "carla") == 0);
    lista_liberar(&lista);
}

static void test_salvar_e_carregar(void) {
    const char *caminho = "teste_alunos.dat";
    ListaAlunos lista, carregada;
    lista_iniciar(&lista);
    lista_iniciar(&carregada);
    Aluno a = criar(1, "Ana", 8, 7, 9), b = criar(2, "Bruno", 5, 6, 5);
    lista_adicionar(&lista, &a);
    lista_adicionar(&lista, &b);
    assert(lista_salvar(&lista, caminho) == 0);
    assert(lista_carregar(&carregada, caminho) == 0);
    assert(carregada.tamanho == 2);
    assert(strcmp(carregada.itens[1].nome, "Bruno") == 0);
    remove(caminho);
    lista_liberar(&lista);
    lista_liberar(&carregada);
}

int main(void) {
    test_media_e_situacao();
    test_adicionar_cresce_e_bloqueia_duplicada();
    test_buscar_e_remover();
    test_ordenacao();
    test_salvar_e_carregar();
    printf("Todos os testes passaram!\n");
    return 0;
}
