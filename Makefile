# Dado Burger - Makefile
#   make        compila  -> jogo.exe (Windows) ou ./jogo (Linux/macOS)
#   make run    compila e executa (usa dados/pedidos.txt e dados/historico.txt)
#   make clean  apaga o executavel e o medicoes.log
#
# Compila AUTOMATICAMENTE todo .c dentro de codigo/ e subpastas:
# para adicionar um modulo novo, basta criar o .c/.h numa dessas pastas.

SRC_DIRS := codigo codigo/archive codigo/estruturas codigo/interface \
            codigo/jogo codigo/medicao
SRC      := $(foreach d,$(SRC_DIRS),$(wildcard $(d)/*.c))
HDR      := $(foreach d,$(SRC_DIRS),$(wildcard $(d)/*.h))
INC      := $(addprefix -I,$(SRC_DIRS))

CC       = gcc
CFLAGS   = -Wall -std=c99 -g $(INC)

ifeq ($(OS),Windows_NT)
  RAYLIB  = raylib-6.0_win64_mingw-w64
  OUT     = jogo.exe
  CFLAGS += -I$(RAYLIB)/include
  LDFLAGS = -L$(RAYLIB)/lib
  LIBS    = -lraylib -lopengl32 -lgdi32 -lwinmm
else
  OUT     = jogo
  LIBS    = -lraylib -lm
  ifeq ($(shell uname -s),Linux)
    LIBS += -lGL -lpthread -ldl -lrt -lX11
  endif
  ifeq ($(shell uname -s),Darwin)
    LIBS  = -lraylib -framework IOKit -framework Cocoa -framework OpenGL
  endif
endif

$(OUT): $(SRC) $(HDR)
	$(CC) $(CFLAGS) -o $(OUT) $(SRC) $(LDFLAGS) $(LIBS)

run: $(OUT)
	./$(OUT)

clean:
	rm -f jogo.exe jogo medicoes.log

.PHONY: run clean
