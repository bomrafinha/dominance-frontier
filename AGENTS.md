# AGENTS.md - Dominance Frontier Engine

Guia operacional para desenvolvimento, compilacao, manutencao e verificacao deste repositorio.

## 1. Visao Geral do Projeto
- **Objetivo**: Ler a descricao de um Grafo de Fluxo de Controle (CFG) por lista de predecessores (`grafo.txt`) e calcular a **Fronteira de Dominancia (`DF`)** de cada nodo, alem de conjuntos de dominadores `D(n)` e dominadores imediatos `idom(n)`.
- **Codigo-fonte**: Localizado em `df_engine/include/` e `df_engine/src/`, escrito em C padrao **ISO C11**.
- **Documentacao**: Armazenada em `documentation/` (especificacao, arquitetura, relatorio teorico e guia de execucao).

## 2. Regras Obrigatorias de Engenharia
1. **Desacoplamento Codigo vs. Contexto Academico**:
   - Arquivos em `df_engine/`, `Makefile`, `CMakeLists.txt`, `run.sh`, `run.cmd` e banners de console devem permanecer estritamente como um projeto independente de engenharia de software (sem nomes de disciplinas, professores, alunos ou atividades).
2. **Padrao C11 e Zero Warnings**:
   - Todo codigo deve compilar sem avisos sob `-std=c11 -Wall -Wextra -pedantic -O2`.
   - Proibido usar headers nao portaveis (`<conio.h>`, `<windows.h>`) ou funcoes POSIX ausentes no C11 padrao.
   - Tolerar quebras de linha `\r\n` e `\n` na entrada.
3. **Gestao de Memoria**:
   - Toda alocacao deve verificar `NULL` e toda estrutura alocada deve ser liberada (`*_liberar`), inclusive em caminhos de erro.
   - Usar `Bitset` dinamico para suportar grafos de tamanho arbitrario.

## 3. Comandos Principais
- **Linux**: `make`, `./run.sh`, `make sanitize`
- **Windows**: `mingw32-make -C df_engine`, `run.cmd`

