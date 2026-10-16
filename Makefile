# Dado Burger - compilacao com raylib
# Uso:  make        (gera ./dado_burger)
#       make run    (roda com dados/pedidos.txt e dados/historico.txt)
#
# Os #include dos modulos nao usam caminho; o -I abaixo resolve todos.
# Quando o grupo tiver as estruturas prontas, coloque avl.c hash.c heap.c
# pilha.c fila.c lista.c (e timer.c) em src/estruturas/ -- o wildcard pega.
# Troque src/jogo/ponte_stub.c pelo seu jogo.c.

CC      = gcc
INC     = -Isrc -Isrc/estruturas -Isrc/jogo -Isrc/io -Isrc/medicao -Isrc/ui
CFLAGS  = -Wall -std=c99 -O2 $(INC)
SRC     = src/main.c \
          src/io/arquivos.c \
          src/jogo/ingredientes.c \
          src/jogo/ponte_stub.c \
          src/medicao/relatorio.c \
          src/ui/ui.c \
          $(wildcard src/estruturas/*.c)
OUT     = dado_burger

UNAME := $(shell uname -s)
ifeq ($(UNAME),Linux)
  LIBS = -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
endif
ifeq ($(UNAME),Darwin)
  LIBS = -lraylib -framework IOKit -framework Cocoa -framework OpenGL
endif
ifneq (,$(findstring MINGW,$(UNAME)))
  LIBS = -lraylib -lopengl32 -lgdi32 -lwinmm
endif

$(OUT): $(SRC)
	$(CC) $(CFLAGS) -o $(OUT) $(SRC) $(LIBS)

run: $(OUT)
	./$(OUT) dados/pedidos.txt dados/historico.txt

clean:
	rm -f $(OUT) medicoes.log

.PHONY: run clean
