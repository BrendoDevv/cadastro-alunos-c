# 🎓 Cadastro de Alunos em C

Sistema de linha de comando para cadastrar alunos, lançar notas, calcular médias e gerar ranking da turma. Escrito em **C (padrão C11)**, com lista dinâmica, persistência em arquivo binário e **testes automatizados**.

![C](https://img.shields.io/badge/C-C11-A8B9CC?style=flat&logo=c&logoColor=black)
![Build](https://img.shields.io/badge/build-make-blue?style=flat)
![Warnings](https://img.shields.io/badge/warnings-0-success?style=flat)

## ✨ Funcionalidades

- ➕ Cadastro de alunos (matrícula, nome e 3 notas)
- 📋 Listagem em ordem alfabética
- 🏆 **Ranking** da turma por média
- 🔍 Busca por matrícula
- ✏️ Edição de notas e remoção de alunos
- 📊 Estatísticas: média da turma, aprovados, recuperação, reprovados e melhor aluno
- 💾 Dados salvos automaticamente em arquivo binário (`alunos.dat`)

## 🧠 Conceitos aplicados

- **Alocação dinâmica de memória** com `realloc` (a lista dobra de capacidade quando enche)
- **Structs**, ponteiros e aritmética com `memmove`
- **Ordenação** com `qsort` e funções de comparação próprias
- **Leitura segura** com `fgets` + `strtol`/`strtof` (sem os problemas clássicos do `scanf`)
- **Modularização**: header (`.h`) separado da implementação (`.c`)
- **Testes** com `assert` e verificação de memória com AddressSanitizer
- Compila sem nenhum aviso com `-Wall -Wextra -Wpedantic`

## ▶️ Como executar

Requer `gcc` e `make` (Linux, macOS ou Windows com MinGW/WSL).

```bash
git clone https://github.com/BrendoDevv/cadastro-alunos-c.git
cd cadastro-alunos-c
make
./cadastro
```

### Rodar os testes

```bash
make test
```

## 💻 Exemplo de uso

```
======= CADASTRO DE ALUNOS =======
 1. Cadastrar aluno
 2. Listar por nome
 3. Ranking por media
 ...
Opcao: 3

Matricula  Nome                               N1     N2     N3   Media  Situacao
------------------------------------------------------------------------------------
100        Ana Souza                         8.0    7.5    9.0    8.17  Aprovado
200        Bruno Lima                        4.0    6.0    5.0    5.00  Recuperacao
```

## 📁 Estrutura

```
├── src/
│   ├── alunos.h        # structs e assinaturas das funções
│   ├── alunos.c        # lista dinâmica, médias, ordenação e arquivos
│   └── main.c          # menu interativo
├── tests/
│   └── test_alunos.c   # testes automatizados
└── Makefile
```

---

Feito por [Brendo Lima](https://www.linkedin.com/in/brendo-alves-7428b22b8/)
