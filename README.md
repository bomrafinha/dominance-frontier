# Dominance Frontier Engine

Motor em C11 para análise de **dominância**, construção da **árvore de dominadores imediatos (`idom`)** e cálculo da **Fronteira de Dominância (`DF`)** sobre Grafos de Fluxo de Controle (CFG — *Control Flow Graph*).

Desenvolvido para a disciplina de **Compiladores** do **Prof. Dr. Ricardo Vargas Dorneles**, com fundamentação nas notas de aula da disciplina e no algoritmo clássico de Cooper, Harvey e Kennedy (*A Simple, Fast Dominance Algorithm*).

---

## Início Rápido com Scripts Automatizados

O repositório disponibiliza scripts prontos que verificam ferramentas, compilam o motor caso o binário ainda não exista e executam os testes:

### No Linux:
```bash
# Execução em lote (processa todos os exemplos e salva em output/<nome>.txt)
./run.sh

# Execução de um arquivo específico (salva em output/<nome>.txt)
./run.sh examples/grafo.txt

# Execução com arquivo de saída personalizado
./run.sh grafo.txt saida_df.txt
```

### No Windows (CMD, PowerShell ou duplo-clique):
```cmd
:: Execução em lote (processa todos os exemplos e salva em output\<nome>.txt)
run.cmd

:: Execução de um arquivo específico (salva em output\<nome>.txt)
run.cmd examples\grafo.txt

:: Execução com arquivo de saída personalizado
run.cmd grafo.txt saida_df.txt
```

### Execução Direta do Binário (lendo `grafo.txt`):
```bash
# Linux
./df_engine/bin/df_engine

# Windows
df_engine\bin\df_engine.exe
```
Sem argumentos, o programa procura automaticamente `grafo.txt` no diretório corrente (ou `examples/grafo.txt` como fallback) e grava o resultado em `saida_df.txt`.

---

## Compilação Manual (Make / MinGW)

```bash
# Linux
make
make run
make clean

# Windows (MSYS2 / MinGW-w64)
mingw32-make -C df_engine
mingw32-make -C df_engine run
mingw32-make -C df_engine clean
```

---

## Estrutura do Workspace

- **[documentation/](documentation/)**:
  - [definicao_original.md](documentation/definicao_original.md): Transcrição literal do enunciado da atividade.
  - [especificacao_trabalho_df.md](documentation/especificacao_trabalho_df.md): Especificação técnica de entrada, saída, regras de borda e requisitos.
  - [funcionamento_do_codigo.md](documentation/funcionamento_do_codigo.md): Arquitetura modular, diagrama de fluxo e detalhamento das estruturas em C.
  - [relatorio_projeto.md](documentation/relatorio_projeto.md): Fundamentação teórica, complexidade algorítmica e validação com todos os casos de teste.
  - [guia_ambiente_e_execucao.md](documentation/guia_ambiente_e_execucao.md): Instruções completas para Windows, Linux e WSL2.
- **[examples/](examples/)**: Casos de teste incluindo o exemplo da definição (`grafo.txt`), variação comentada, estrutura diamante e grafos de 7, 12 e 13 nodos das notas de aula.
- **[df_engine/](df_engine/)**:
  - `include/` e `src/`: Código-fonte modular em ISO C11 (`bitset`, `graph_parser`, `dominance`, `io_formatter`, `main`).
  - `bin/`: Diretório dos binários compilados (`df_engine` para Linux e `df_engine.exe` estático para Windows).
  - `Makefile` e `CMakeLists.txt`: Scripts de build multiplataforma.
- **[grafo.txt](grafo.txt)**: Arquivo de entrada padrão pronto na raiz para execução direta sem argumentos.
- **[output/](output/)**: Diretório onde os resultados gerados em lote são gravados.
- **[run.sh](run.sh)** e **[run.cmd](run.cmd)**: Scripts de execução e automação para Linux e Windows.
- **[Makefile](Makefile)**: Atalho de compilação na raiz do repositório.
- **Configurações de Agentes e IDEs**:
  - [AGENTS.md](AGENTS.md): Guia de contexto e regras para agentes autônomos.
  - [.agents/rules/compiladores_df.md](.agents/rules/compiladores_df.md): Regras de engenharia, desacoplamento e algoritmos.
  - [.agents/skills/dominance-frontier-analysis/SKILL.md](.agents/skills/dominance-frontier-analysis/SKILL.md): Procedimento de análise de dominância e fronteira de dominância.
  - [.agents/skills/c-cross-platform/SKILL.md](.agents/skills/c-cross-platform/SKILL.md): Boas práticas de portabilidade em C11.
  - [.github/copilot-instructions.md](.github/copilot-instructions.md): Instruções para GitHub Copilot e VSCode.
  - `.vscode/`: Tarefas de build, configuração de debug (GDB) e ajustes do editor.

