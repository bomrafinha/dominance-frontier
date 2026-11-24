---
name: c-cross-platform
description: Padroes de portabilidade em C11 entre Windows (MinGW/MSYS2) e Linux (GCC/Clang).
---

# Praticas de Portabilidade em C11

1. **Headers Padrao**: Utilizar apenas headers ISO C11 (`<stdio.h>`, `<stdlib.h>`, `<stdint.h>`, `<stdbool.h>`, `<stddef.h>`, `<string.h>`, `<ctype.h>`, `<errno.h>`, `<limits.h>`).
2. **Sem Extensoes Proprias**: Evitar `__builtin_popcountll`, `strdup`, `getline` ou `<conio.h>`. Implementar utilitarios equivalentes em C puro.
3. **Quebras de Linha**: Tratar `\r\n` e `\n` via `isspace((unsigned char)c)` no parser; manter LF nos fontes C e scripts `.sh`, e CRLF nos scripts `.cmd`.
4. **Linkagem Estatica no Windows**: No `Makefile`, usar `LDFLAGS = -static` quando `OS=Windows_NT` para gerar executavel independente de DLLs.

