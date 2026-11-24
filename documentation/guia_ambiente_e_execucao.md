# Guia de Ambiente, Compilação e Execução

Este documento descreve como compilar, testar e executar o **Dominance Frontier Engine (`df_engine`)** em Linux, WSL2 e Windows.

---

## 1. Requisitos de Sistema

- **Compilador C compatível com ISO C11**: GCC (`gcc`) ou Clang (`clang`).
- **Automação de Build (opcional, recomendada)**: GNU Make (`make` no Linux, `mingw32-make` no Windows/MSYS2) ou CMake (`>= 3.12`).

---

## 2. Execução Rápida (Recomendada)

O projeto já inclui binários pré-compilados em `df_engine/bin/`, além de scripts que recompilam automaticamente se necessário.

### Windows (`run.cmd`)
Abra o **Prompt de Comando (CMD)** ou **PowerShell** na pasta `dominance-frontier`:

```cmd
:: Processar todos os arquivos de examples\ e gravar resultados em output\
run.cmd

:: Processar um arquivo especifico (saida automatica em output\grafo.txt)
run.cmd examples\grafo.txt

:: Informar entrada e saida explicitas
run.cmd grafo.txt saida_df.txt
```

### Linux / WSL2 (`run.sh`)
No terminal Bash dentro de `dominance-frontier`:

```bash
chmod +x run.sh

# Modo em lote (processa todos os arquivos de examples/)
./run.sh

# Arquivo especifico
./run.sh examples/grafo.txt

# Entrada e saida personalizadas
./run.sh grafo.txt saida_df.txt
```

### Execução Direta Sem Scripts
Estando na pasta onde existe um arquivo `grafo.txt`:
- **Windows**: `df_engine\bin\df_engine.exe`
- **Linux**: `./df_engine/bin/df_engine`

Por padrão, lê `./grafo.txt` (ou `examples/grafo.txt`) e gera `saida_df.txt`.

---

## 3. Compilação Manual

### Linux / WSL2
```bash
# Via Makefile na raiz
make
make clean

# Com AddressSanitizer e UndefinedBehaviorSanitizer (diagnostico de memoria)
make sanitize
./df_engine/bin/df_engine_asan examples/exemplo_slides_13_nodos.txt /tmp/out.txt
```

### Windows (MSYS2 UCRT64 / MinGW-w64)
> **Nota**: caso exista outra ferramenta chamada `make` no `PATH` (como Embarcadero Make), utilize explicitamente `mingw32-make` ou chame o `gcc` diretamente.

```powershell
# Usando mingw32-make
mingw32-make -C df_engine clean all

# Ou compilando diretamente via gcc (binario estatico standalone)
gcc -std=c11 -Wall -Wextra -pedantic -O2 -static -I df_engine\include df_engine\src\*.c -o df_engine\bin\df_engine.exe
```

### Via CMake (opcional)
```bash
cmake -B df_engine/build -S df_engine
cmake --build df_engine/build
```

