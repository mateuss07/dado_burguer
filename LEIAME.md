# Dado Burger (INF01203) – C + raylib

## Como rodar (Windows + VS Code)

Pré-requisitos: **w64devkit** em `C:\w64devkit` e a extensão **C/C++** (Microsoft).
Abra a **pasta `DADO_BURGUER`** no VS Code (File → Open Folder), não um arquivo solto.

| Atalho | O que faz |
|---|---|
| `Ctrl+Shift+B` | Compila tudo (`jogo.exe`) |
| `F5` | Compila e roda com depurador |
| `Terminal → Run Task → Compilar e rodar` | Compila e abre o jogo |
| `make run` (terminal do w64devkit) | Idem |

Não precisa passar argumentos: sem eles o jogo lê `dados/pedidos.txt` e
`dados/historico.txt`. Na apresentação use os arquivos finais assim:
`jogo.exe pedidos_final.txt historico_final.txt` (o enunciado exige isso via argv).

> Os arquivos em `dados/` que vieram no projeto estão **vazios**: copie para lá o
> `pedidos.txt` e o `historico.txt` do material da aula.

## Estrutura

```
DADO_BURGUER/
├── Makefile              compila tudo que estiver em codigo/
├── .vscode/              tasks (compilar/rodar), launch (F5), IntelliSense
├── dados/                pedidos.txt, historico.txt
├── assets/               sprites/fontes/sons (extras)
├── relatorio/            (crie aqui o PDF do relatório)
├── raylib-6.0_win64_mingw-w64/
└── codigo/
    ├── main.c            carga inicial + argv (pronto)
    ├── archive/          arquivos.c/.h   leitura/gravação de arquivos (pronto)
    ├── interface/        ui.c/.h         telas raylib (pronto)
    ├── medicao/          relatorio, metricas.h, timer (prontos)
    ├── jogo/
    │   ├── ingredientes.c/.h   Tabela 1 (pronto)
    │   ├── ponte.h             contrato interface <-> jogo (pronto)
    │   └── jogo.c              ★ AQUI VOCÊ CODA ★
    └── estruturas/
        ├── abp, filaEnc, pilhaEnc, listaEnc      (já existem: adaptar)
        └── hash, heap, listaCont, ordenacao      (vazios: criar)
```

## Onde codar

Tudo converge para **`codigo/jogo/jogo.c`**, dividido em blocos `[1]` a `[10]`
(cada um diz qual estrutura usar e quais métricas de `g_met` preencher).
Enquanto um bloco tiver `TODO(grupo)`, a interface roda com dados de demonstração.

1. Crie/adapte as estruturas em `codigo/estruturas/` (os `.c` são compilados sozinhos).
2. Dê `#include` delas em `jogo.c` e implemente os blocos na ordem.
3. Parâmetros configuráveis (paciência, nº de clientes, validades, m da hash):
   `#define` no topo de `jogo.c` (valores provisórios do exemplo do PDF).

## Declaração de uso de IA (modelo para a seção 6 do relatório)

> **Ferramenta:** Claude (Anthropic).
> **Finalidade / artefatos:** interface gráfica em raylib (`ui.c`), leitura e escrita
> de arquivos e tratamento de erros (`arquivos.c`), formatação do relatório e do log
> (`relatorio.c`), tabela de ingredientes (`ingredientes.c`), contrato de interface
> (`ponte.h`, `metricas.h`), `main.c` (argumentos de linha de comando e caminhos
> padrão), `Makefile`, configuração do VS Code, organização das pastas, e os
> comentários-guia/esqueleto em `jogo.c` e nos arquivos vazios de `estruturas/`.
> `timer.c/.h` são do professor.
> **Não foi utilizada** para implementar, alterar, explicar ou depurar AVL, tabela hash,
> listas, pilha, fila, heap, algoritmos de ordenação nem a lógica de contagem de métricas.

(Ajustem se usarem IA em mais alguma coisa: **todo** uso precisa estar declarado.
Em caso de dúvida se a interface gráfica via IA é permitida, perguntem ao professor.)
