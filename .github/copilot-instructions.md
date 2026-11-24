# Instrucoes de Desenvolvimento - Dominance Frontier Engine

- Mantenha o codigo estritamente em **ISO C11** (`-std=c11 -Wall -Wextra -pedantic -O2`) sem avisos de compilacao.
- Preserve o desacoplamento: nenhum arquivo de codigo-fonte (`df_engine/`), build ou script deve mencionar contexto academico, disciplinas, professores ou atividades.
- Toda alteracao nos modulos (`bitset`, `graph_parser`, `dominance`, `io_formatter`) deve preservar comentarios Doxygen detalhados e ser validada executando os casos em `examples/`.
- Sempre verifique vazamentos de memoria ou comportamento indefinido com `-fsanitize=address,undefined` quando houver mudancas no codigo C.

