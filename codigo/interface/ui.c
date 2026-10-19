/* ==========================================================================
 *  ui.c  Interface grafica (raylib) do Dado Burger.
 *
 *  Modo imediato: cada quadro desenha a tela e le o mouse/teclado. Esta
 *  camada so conversa com o resto do programa pela "ponte" (ponte.h) e pelo
 *  relatorio (relatorio.h). Nenhuma estrutura de dados e usada aqui.
 * ========================================================================== */
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "raylib.h"
#include "ui.h"
#include "ponte.h"
#include "relatorio.h"

#define LARG 1200
#define ALT   720

typedef enum {
    TELA_MENU, TELA_COMO_JOGAR, TELA_NOME, TELA_JOGO,
    TELA_RELATORIO, TELA_HISTORICO
} Tela;

typedef enum {
    ACAO_NENHUMA, ACAO_PREPARAR, ACAO_ADICIONAR, ACAO_REMOVER, ACAO_DESISTIR
} TipoAcao;

typedef struct { TipoAcao tipo; Ingrediente ing; } AcaoUI;

/* ---------------- Paleta ---------------- */
static const Color COR_FUNDO  = {250, 238, 214, 255};
static const Color COR_TOPO   = {176,  36,  36, 255};
static const Color COR_TEXTO  = { 50,  30,  20, 255};
static const Color COR_PAINEL = {255, 250, 238, 255};
static const Color COR_BORDA  = {120,  80,  50, 255};
static const Color COR_BOTAO  = {196,  74,  40, 255};
static const Color COR_BOTAO2 = { 70, 120,  70, 255};
static const Color COR_PRATO  = {205, 195, 180, 255};

static const Color COR_ING[NUM_ING] = {
    {222, 168,  92, 255},   /* pao de cima   */
    {200,  40,  40, 255},   /* ketchup       */
    {232, 190,  30, 255},   /* mostarda      */
    {110, 150,  50, 255},   /* picles        */
    {120, 205,  95, 255},   /* alface        */
    {250, 228, 140, 255},   /* queijo suico  */
    {240, 150,  30, 255},   /* cheddar       */
    {205, 160, 205, 255},   /* cebola        */
    {235,  90,  70, 255},   /* tomate        */
    {105,  58,  40, 255},   /* carne         */
    {248, 244, 220, 255},   /* ovo frito     */
    {185,  65,  60, 255}    /* bacon         */
};

static const Color PELE[5] = {
    {255, 214, 170, 255}, {224, 172, 120, 255}, {170, 112,  74, 255},
    {120,  76,  50, 255}, {245, 190, 150, 255}
};

/* ---------------- Estado da interface ---------------- */
static Tela            tela = TELA_MENU;
static int             sair = 0;

static char            nome_jogador[MAX_NOME + 1] = "";
static int             nome_len = 0;
static char            aviso_nome[96] = "";

static EstadoVisual    est;
static char            msg[128] = "";

static char            rel_texto[4096];

static int             hist_modo = -1;   /* -1 = ainda nao ordenou */
static int             hist_topo = 0;
static char            hist_aviso[96] = "";

/* ---------------- Utilitarios de desenho ---------------- */

static Color clarear(Color c, int d)
{
    int r = c.r + d, g = c.g + d, b = c.b + d;
    c.r = (unsigned char)(r > 255 ? 255 : r);
    c.g = (unsigned char)(g > 255 ? 255 : g);
    c.b = (unsigned char)(b > 255 ? 255 : b);
    return c;
}

static Font g_fonte;   /* fonte do jogo, carregada em ui_executar */

static void desenha_texto(const char *t, int x, int y, int tam, Color c)
{
    DrawTextEx(g_fonte, t, (Vector2){ (float)x, (float)y }, (float)tam, 1, c);
}

static int mede_texto(const char *t, int tam)
{
    return (int)MeasureTextEx(g_fonte, t, (float)tam, 1).x;
}

// Todos os DrawText/MeasureText abaixo passam a usar a fonte
#define DrawText    desenha_texto
#define MeasureText mede_texto

static void texto_centro(const char *t, int cx, int y, int tam, Color c)
{
    DrawText(t, cx - MeasureText(t, tam) / 2, y, tam, c);
}

/* Botao: retorna 1 no quadro em que foi clicado. */
static int botao(Rectangle r, const char *txt, int tam, int ativo, Color base)
{
    Vector2 m = GetMousePosition();
    int sobre = ativo && CheckCollisionPointRec(m, r);
    Color f = !ativo ? (Color){190, 180, 170, 255} : (sobre ? clarear(base, 30) : base);
    int w = MeasureText(txt, tam);

    DrawRectangleRec(r, f);
    DrawRectangleLinesEx(r, 2, COR_BORDA);
    DrawText(txt, (int)(r.x + (r.width - w) / 2),
             (int)(r.y + (r.height - tam) / 2), tam, ativo ? WHITE : GRAY);
    return sobre && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

static void painel(Rectangle r)
{
    DrawRectangleRec(r, COR_PAINEL);
    DrawRectangleLinesEx(r, 2, COR_BORDA);
}

static Color cor_texto_sobre(Color c)
{
    int lum = (299 * c.r + 587 * c.g + 114 * c.b) / 1000;
    return lum < 140 ? WHITE : COR_TEXTO;
}



/* ---------------- Assets (sprites) ---------------- */
#define NUM_SPRITES_CLIENTE 5          /* quantos rostos diferentes voce tem */

static Texture2D g_tex_cliente[NUM_SPRITES_CLIENTE];
static Texture2D g_tex_ing[NUM_ING];   /* na ordem do enum Ingrediente      */
static Texture2D g_tex_pao_baixo;

/* Nome do arquivo de cada ingrediente, na MESMA ordem do enum (ingredientes.h) */
static const char *ARQ_ING[NUM_ING] = {
    "pao_cima", "ketchup", "mostarda", "picles", "alface", "queijo_suico",
    "queijo_cheddar", "cebola", "tomate", "carne", "ovo", "bacon"
};

/* Carrega um PNG. Se o arquivo nao existir, devolve textura vazia (id 0) e o
 * jogo continua usando o desenho antigo daquele item. */
static Texture2D carregar_sprite(const char *caminho)
{
    Texture2D t = { 0 };
    if (FileExists(caminho)) {
        t = LoadTexture(caminho);
        SetTextureFilter(t, TEXTURE_FILTER_BILINEAR);
    }
    return t;
}

static void carregar_assets(void)
{
    int i;
    for (i = 0; i < NUM_SPRITES_CLIENTE; i++)
        g_tex_cliente[i] = carregar_sprite(
            TextFormat("assets/sprites/clientes/cliente%d.png", i + 1));
    for (i = 0; i < NUM_ING; i++)
        g_tex_ing[i] = carregar_sprite(
            TextFormat("assets/sprites/ingredientes/%s.png", ARQ_ING[i]));
    g_tex_pao_baixo = carregar_sprite("assets/sprites/ingredientes/pao_baixo.png");
}

static void descarregar_assets(void)
{
    int i;
    for (i = 0; i < NUM_SPRITES_CLIENTE; i++)
        if (g_tex_cliente[i].id != 0) UnloadTexture(g_tex_cliente[i]);
    for (i = 0; i < NUM_ING; i++)
        if (g_tex_ing[i].id != 0) UnloadTexture(g_tex_ing[i]);
    if (g_tex_pao_baixo.id != 0) UnloadTexture(g_tex_pao_baixo);
}

/* Uma camada do hamburguer: sprite (esticado no retangulo) se existir,
 * senao o retangulo colorido com o nome, como antes. */
static void desenha_camada(Texture2D t, int x, int y, int w, int h,
                           Color c, const char *nome, int tam)
{
    if (t.id != 0) {
        DrawTexturePro(t, (Rectangle){ 0, 0, (float)t.width, (float)t.height },
                       (Rectangle){ (float)x, (float)y, (float)w, (float)h },
                       (Vector2){ 0, 0 }, 0.0f, WHITE);
    } else {
        DrawRectangleRounded((Rectangle){ (float)x, (float)y, (float)w, (float)h },
                             0.4f, 6, c);
        texto_centro(nome, x + w / 2, y + (h - tam) / 2, tam, cor_texto_sobre(c));
    }
}




/* Desenha uma pilha de camadas (simbolos de baixo p/ cima) sobre um prato.
 * O pao de baixo e sempre desenhado. */
#define SOBREPOSICAO    0.40f
#define LARG_REF_SPRITE 120.0f   /* largura "normal" dos seus sprites (px)      */
#define ALT_FALLBACK    36.0f    /* altura da camada SEM sprite (retangulo)     */

/* Textura da camada k (0 = pao de baixo; 1.. = camadas[k-1]); id 0 = sem sprite */
static Texture2D textura_camada(const char *camadas, int k)
{
    int ing;
    if (k == 0) return g_tex_pao_baixo;
    ing = ing_de_simbolo(camadas[k - 1]);
    if (ing >= 0) return g_tex_ing[ing];
    return (Texture2D){ 0 };
}

static void desenha_pilha(int cx, int base_y, const char *camadas,
                          int largura, int h_max, int altura_max)
{
    int total = (int)strlen(camadas) + 1;      /* camadas + pao de baixo */
    float soma = 0.0f, s, by;
    int k, tam;

    (void)h_max;                               /* nao e mais usado */

    /* 1) altura total na escala 1, para achar a escala que cabe */
    for (k = 0; k < total; k++) {
        Texture2D t = textura_camada(camadas, k);
        float hn = (t.id != 0) ? (float)t.height : ALT_FALLBACK;
        soma += (k < total - 1) ? hn * SOBREPOSICAO : hn;
    }
    s = (float)largura / LARG_REF_SPRITE;
    if (soma * s > (float)altura_max) s = (float)altura_max / soma;

    tam = (int)(ALT_FALLBACK * s) - 8;         /* tamanho do texto do retangulo */
    if (tam < 8) tam = 8;
    if (tam > 15) tam = 15;

    DrawEllipse(cx, base_y + 8, largura * 0.62f, 11, COR_PRATO);

    /* 2) de baixo para cima: as de cima cobrem a base das de baixo */
    by = (float)base_y;
    for (k = 0; k < total; k++) {
        Texture2D t = textura_camada(camadas, k);
        int ing = (k == 0) ? (int)ING_PAO_CIMA : ing_de_simbolo(camadas[k - 1]);
        float hn;

        if (t.id != 0) {
            float w = (float)t.width * s, h = (float)t.height * s;
            DrawTexturePro(t, (Rectangle){ 0, 0, (float)t.width, (float)t.height },
                           (Rectangle){ (float)cx - w / 2, by - h, w, h },
                           (Vector2){ 0, 0 }, 0.0f, WHITE);
            hn = (float)t.height;
        } else {                               /* sem sprite: retangulo antigo */
            int h = (int)(ALT_FALLBACK * s);
            desenha_camada(t, cx - largura / 2, (int)by - h, largura, h - 2,
                           ing >= 0 ? COR_ING[ing] : MAGENTA,
                           k == 0 ? "Pão (de baixo)"
                                  : (ing >= 0 ? ing_nome((Ingrediente)ing) : "?"),
                           tam);
            hn = ALT_FALLBACK;
        }
        by -= hn * s * SOBREPOSICAO;
    }
}

static void barra_paciencia(int x, int y, int w, int h, int atual, int maxima)
{
    float f = maxima > 0 ? (float)atual / (float)maxima : 0.0f;
    Color c;
    if (f < 0.0f) f = 0.0f;
    if (f > 1.0f) f = 1.0f;
    c = f > 0.5f ? (Color){80, 170, 80, 255}
      : f > 0.25f ? (Color){230, 170, 40, 255}
                  : (Color){200, 50, 50, 255};
    DrawRectangle(x, y, w, h, (Color){225, 215, 200, 255});
    DrawRectangle(x, y, (int)((float)w * f), h, c);
    DrawRectangleLines(x, y, w, h, COR_BORDA);
}

static void desenha_cliente(int cx, int cy, int raio, int estilo, int destaque)
{
    Texture2D t = g_tex_cliente[estilo % NUM_SPRITES_CLIENTE];

    if (t.id != 0) {
        DrawTexturePro(t, (Rectangle){ 0, 0, (float)t.width, (float)t.height },
                       (Rectangle){ (float)(cx - raio), (float)(cy - raio),
                                    (float)(2 * raio), (float)(2 * raio) },
                       (Vector2){ 0, 0 }, 0.0f, WHITE);
    } else {                                   /* sem sprite: rosto antigo */
        DrawCircle(cx, cy, (float)raio, PELE[estilo % 5]);
        DrawCircle(cx - raio / 3, cy - raio / 6, 2, COR_TEXTO);
        DrawCircle(cx + raio / 3, cy - raio / 6, 2, COR_TEXTO);
        DrawRectangle(cx - raio / 3, cy + raio / 3, (2 * raio) / 3, 2, COR_TEXTO);
    }
    if (destaque) DrawCircleLines(cx, cy, (float)raio + 2, COR_TOPO);
}

static void barra_titulo(const char *titulo)
{
    DrawRectangle(0, 0, LARG, 60, COR_TOPO);
    DrawText(titulo, 24, 16, 30, WHITE);
}

/* ---------------- Menu ---------------- */

static void tela_menu(void)
{
    int cx = LARG / 2;
    Rectangle r = {(float)cx - 160, 250, 320, 62};

    texto_centro("DADO BURGER", cx, 90, 76, COR_TOPO);
    desenha_pilha(210, 600, "nkmpsaz", 240, 34, 420);

    if (botao(r, "Novo jogo (N)", 26, 1, COR_BOTAO) || IsKeyPressed(KEY_N)) {
        nome_len = 0; nome_jogador[0] = '\0'; aviso_nome[0] = '\0';
        tela = TELA_NOME;
    }
    r.y += 82;
    if (botao(r, "Como jogar (C)", 26, 1, COR_BOTAO) || IsKeyPressed(KEY_C))
        tela = TELA_COMO_JOGAR;
    r.y += 82;
    if (botao(r, "Histórico (H)", 26, 1, COR_BOTAO) || IsKeyPressed(KEY_H)) {
        hist_modo = -1; hist_topo = 0; hist_aviso[0] = '\0';
        tela = TELA_HISTORICO;
    }
    r.y += 82;
    if (botao(r, "Sair", 26, 1, COR_BOTAO2)) sair = 1;
}

/* ---------------- Como jogar ---------------- */

static void tela_como_jogar(void)
{
    static const char *regras[] = {
        "OBJETIVO: atender todos os clientes da fila, na ordem de chegada,",
        "montando exatamente o hambúrguer pedido, antes que a paciência",
        "do cliente da frente acabe.",
        "",
        "AÇÕES (cada uma consome 1 turno):",
        "  - Preparar um ingrediente (vai para o estoque)",
        "  - Adicionar um ingrediente ao hambúrguer (empilha)",
        "  - Remover o ingrediente do topo (é descartado)",
        "Consultas (ver estoque, ver pedido) não consomem turno.",
        "",
        "O pão de baixo já está no prato. Feche com o pão de cima:",
        "não dá para adicionar nada acima dele.",
        "",
        "PACIÊNCIA: só diminui para o cliente da frente da fila.",
        "DERROTA: paciência zerada antes de concluir o pedido.",
        "VITÓRIA: todos os clientes atendidos.",
        "Pontuação = número de clientes atendidos.",
        "",
        "TECLAS: letra do ingrediente = adicionar;",
        "Shift + letra = preparar; Backspace = remover do topo."
    };
    int n = (int)(sizeof regras / sizeof regras[0]);
    int i;

    barra_titulo("Como jogar");
    painel((Rectangle){20, 80, 620, 560});
    for (i = 0; i < n; i++)
        DrawText(regras[i], 36, 94 + i * 27, 18, COR_TEXTO);

    painel((Rectangle){660, 80, 520, 560});
    DrawText("Ingredientes", 676, 94, 22, COR_TEXTO);
    for (i = 0; i < NUM_ING; i++) {
        Ingrediente ing = (Ingrediente)i;
        int y = 130 + i * 40;
        const char *tipo = !ing_requer_preparo(ing) ? "sem preparo, ilimitado"
                         : ing_perecivel(ing)       ? "preparo, perecível"
                                                    : "preparo, não perece";
        DrawRectangle(676, y, 30, 30, COR_ING[i]);
        DrawRectangleLines(676, y, 30, 30, COR_BORDA);
        DrawText(TextFormat("%c", ing_simbolo(ing)), 686, y + 6, 20,
                 cor_texto_sobre(COR_ING[i]));
        DrawText(ing_nome(ing), 720, y + 6, 18, COR_TEXTO);
        DrawText(tipo, 900, y + 8, 14, GRAY);
    }

    if (botao((Rectangle){LARG - 200, ALT - 60, 180, 44}, "Voltar", 22, 1, COR_BOTAO2)
        || IsKeyPressed(KEY_ESCAPE))
        tela = TELA_MENU;
}

/* ---------------- Nome do jogador ---------------- */

static void tela_nome(void)
{
    int k;
    int cx = LARG / 2;
    int ok = 0;
    Rectangle caixa = {(float)cx - 220, 300, 440, 56};

    barra_titulo("Novo jogo");
    texto_centro("Qual é o seu nome?", cx, 230, 30, COR_TEXTO);

    while ((k = GetCharPressed()) > 0) {
        if (k >= 32 && k <= 126 && k != ';' && k != ',' && nome_len < MAX_NOME) {
            nome_jogador[nome_len++] = (char)k;
            nome_jogador[nome_len] = '\0';
        }
    }
    if (IsKeyPressed(KEY_BACKSPACE) && nome_len > 0)
        nome_jogador[--nome_len] = '\0';

    DrawRectangleRec(caixa, WHITE);
    DrawRectangleLinesEx(caixa, 3, COR_BORDA);
    DrawText(nome_jogador, (int)caixa.x + 14, (int)caixa.y + 14, 28, COR_TEXTO);
    if (((int)(GetTime() * 2)) % 2 == 0)
        DrawRectangle((int)caixa.x + 18 + MeasureText(nome_jogador, 28),
                      (int)caixa.y + 12, 3, 32, COR_TEXTO);

    if (aviso_nome[0])
        texto_centro(aviso_nome, cx, 380, 20, COR_TOPO);

    if (botao((Rectangle){(float)cx - 160, 430, 320, 56}, "Começar (Enter)", 24, 1, COR_BOTAO)
        || IsKeyPressed(KEY_ENTER))
        ok = 1;
    if (botao((Rectangle){(float)cx - 160, 500, 320, 44}, "Voltar", 20, 1, COR_BOTAO2)
        || IsKeyPressed(KEY_ESCAPE)) {
        tela = TELA_MENU;
        return;
    }

    if (ok) {
        /* tira espacos das pontas */
        int ini = 0;
        while (nome_jogador[ini] == ' ') ini++;
        if (ini > 0) memmove(nome_jogador, nome_jogador + ini, strlen(nome_jogador + ini) + 1);
        nome_len = (int)strlen(nome_jogador);
        while (nome_len > 0 && nome_jogador[nome_len - 1] == ' ')
            nome_jogador[--nome_len] = '\0';
        if (nome_len == 0) { strcpy(nome_jogador, "Jogador"); nome_len = 7; }

        if (!jogo_iniciar_partida()) {
            snprintf(aviso_nome, sizeof aviso_nome, "Não foi possível iniciar a partida.");
        } else {
            msg[0] = '\0';
            jogo_estado(&est);
            tela = TELA_JOGO;
        }
    }
}

/* ---------------- Partida ---------------- */

static void desenha_ingrediente(int i, const EstadoVisual *e, AcaoUI *acao)
{
    Ingrediente ing = (Ingrediente)i;
    int col = i % 3, lin = i / 3;
    int x = 720 + col * 150, y = 84 + lin * 118;
    int w = 140, h = 108;
    int estoque = e->estoque[i];
    int tem = (estoque != 0);
    int shift = IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_RIGHT_SHIFT);
    int tecla = toupper((unsigned char)ing_simbolo(ing));
    Color c = COR_ING[i];

    painel((Rectangle){(float)x, (float)y, (float)w, (float)h});
    DrawRectangle(x + 2, y + 2, w - 4, 24, c);
    DrawText(TextFormat("%c  %s", toupper((unsigned char)ing_simbolo(ing)), ing_nome(ing)),
             x + 8, y + 6, 15, cor_texto_sobre(c));

    if (estoque < 0)
        DrawText("Estoque: ilimitado", x + 8, y + 32, 14, COR_TEXTO);
    else
        DrawText(TextFormat("Estoque: %d", estoque), x + 8, y + 32, 14, COR_TEXTO);

    if (ing_perecivel(ing) && e->validade_topo[i] >= 0)
        DrawText(TextFormat("Próx. vence em %d", e->validade_topo[i]),
                 x + 8, y + 50, 13, COR_TOPO);

    if (ing_requer_preparo(ing)) {
        if (botao((Rectangle){(float)x + 4, (float)y + 74, 64, 28}, "Preparar", 14, 1, COR_BOTAO2)) {
            acao->tipo = ACAO_PREPARAR; acao->ing = ing;
        }
        if (botao((Rectangle){(float)x + 72, (float)y + 74, 64, 28}, "Adicionar", 14, tem, COR_BOTAO)) {
            acao->tipo = ACAO_ADICIONAR; acao->ing = ing;
        }
    } else {
        if (botao((Rectangle){(float)x + 4, (float)y + 74, 132, 28}, "Adicionar", 16, tem, COR_BOTAO)) {
            acao->tipo = ACAO_ADICIONAR; acao->ing = ing;
        }
    }

    if (IsKeyPressed(tecla)) {
        acao->tipo = shift ? ACAO_PREPARAR : ACAO_ADICIONAR;
        acao->ing = ing;
        /* ingrediente sem preparo + Shift: trata como adicionar */
        if (!ing_requer_preparo(ing)) acao->tipo = ACAO_ADICIONAR;
    }
}

static void desenha_fila(const EstadoVisual *e)
{
    int mostrar = e->clientes_na_fila < 24 ? e->clientes_na_fila : 24;
    int i;

    DrawText("Fila de clientes (frente à esquerda)", 20, 548, 16, COR_TEXTO);
    for (i = 0; i < mostrar; i++)
        desenha_cliente(50 + i * 58, 604, i == 0 ? 28 : 22,
                        e->clientes_atendidos + i, i == 0);
    if (e->clientes_na_fila > mostrar)
        DrawText(TextFormat("+%d", e->clientes_na_fila - mostrar),
                 50 + mostrar * 58, 594, 20, COR_TEXTO);
}

static void desenha_jogo(const EstadoVisual *e, AcaoUI *acao)
{
    int i;
    int atual = e->clientes_atendidos + 1;

    /* Cabecalho */
    DrawRectangle(0, 0, LARG, 60, COR_TOPO);
    DrawText("Dado Burger", 24, 16, 30, WHITE);
    DrawText(TextFormat("Jogador: %s", nome_jogador), 300, 20, 20, WHITE);
    DrawText(TextFormat("Cliente %d de %d", atual > e->clientes_total ? e->clientes_total : atual,
                        e->clientes_total), 560, 20, 20, WHITE);
    DrawText(TextFormat("Atendidos: %d", e->clientes_atendidos), 780, 20, 20, WHITE);
    DrawText(TextFormat("Turno: %d", e->turno_atual), 980, 20, 20, WHITE);

    /* Pedido do cliente (esquerda) */
    painel((Rectangle){20, 76, 310, 424});
    DrawText("Pedido do cliente", 34, 86, 22, COR_TEXTO);
    DrawText(TextFormat("Código #%d", e->codigo_pedido), 34, 112, 16, GRAY);
    desenha_pilha(175, 470, e->receita, 230, 30, 330);

    /* Hamburguer montado (centro) */
    painel((Rectangle){345, 76, 350, 424});
    DrawText("Seu hambúrguer", 359, 86, 22, COR_TEXTO);
    DrawText(TextFormat("%d ingrediente(s) na pilha", (int)strlen(e->montado)), 359, 112, 16, GRAY);
    desenha_pilha(520, 470, e->montado, 250, 30, 330);

    /* Botoes de apoio */
    if (botao((Rectangle){345, 508, 215, 34}, "Remover do topo (Backspace)", 14, 1, COR_BOTAO)
        || IsKeyPressed(KEY_BACKSPACE))
        acao->tipo = ACAO_REMOVER;
    if (botao((Rectangle){575, 508, 120, 34}, "Desistir", 16, 1, COR_BOTAO2))
        acao->tipo = ACAO_DESISTIR;

    /* Paciencia */
    DrawText(TextFormat("Paciência do cliente: %d / %d turnos",
                        e->paciencia_atual, e->paciencia_maxima), 20, 510, 16, COR_TEXTO);
    barra_paciencia(20, 530, 310, 14, e->paciencia_atual, e->paciencia_maxima);

    /* Ingredientes (direita) */
    for (i = 0; i < NUM_ING; i++)
        desenha_ingrediente(i, e, acao);

    desenha_fila(e);

    /* Mensagem e dicas */
    if (msg[0]) DrawText(msg, 20, 650, 20, COR_TOPO);
}

static void encerrar_partida(void)
{
    jogo_encerrar_partida(nome_jogador, est.pontuacao);
    g_met.partida_valida = 1;
    log_atualizar(&g_met);
    relatorio_formatar(&g_met, rel_texto, sizeof rel_texto);
}

static void tela_jogo(void)
{
    AcaoUI acao = {ACAO_NENHUMA, ING_PAO_CIMA};
    ResultadoAcao r;

    jogo_estado(&est);
    if (est.situacao != PARTIDA_EM_ANDAMENTO) {
        encerrar_partida();
        tela = TELA_RELATORIO;
        return;
    }

    ClearBackground(COR_FUNDO);
    desenha_jogo(&est, &acao);

    switch (acao.tipo) {
    case ACAO_PREPARAR:
        r = jogo_preparar(acao.ing);
        snprintf(msg, sizeof msg, "%s", r.mensagem);
        break;
    case ACAO_ADICIONAR:
        r = jogo_adicionar(acao.ing);
        snprintf(msg, sizeof msg, "%s", r.mensagem);
        break;
    case ACAO_REMOVER:
        r = jogo_remover_topo();
        snprintf(msg, sizeof msg, "%s", r.mensagem);
        break;
    case ACAO_DESISTIR:
        jogo_desistir();
        break;
    default:
        break;
    }
}

/* ---------------- Relatorio ---------------- */

static void tela_relatorio(void)
{
    const char *titulo, *p;
    Color cor;
    int linhas = 0, por_col, i, col, lin;
    char linha[160];

    switch (est.situacao) {
    case PARTIDA_VITORIA:     titulo = "VITÓRIA!";          cor = COR_BOTAO2; break;
    case PARTIDA_DERROTA:     titulo = "DERROTA";           cor = COR_TOPO;   break;
    default:                  titulo = "PARTIDA ENCERRADA"; cor = COR_BORDA;  break;
    }

    DrawRectangle(0, 0, LARG, 90, cor);
    DrawText(titulo, 24, 12, 42, WHITE);
    DrawText(TextFormat("%s  -  pontuação: %d de %d clientes", nome_jogador,
                        est.pontuacao, est.clientes_total), 24, 60, 20, WHITE);

    for (p = rel_texto; *p; p++) if (*p == '\n') linhas++;
    por_col = (linhas + 1) / 2;

    painel((Rectangle){20, 106, 1160, 540});
    p = rel_texto;
    i = 0;
    while (*p) {
        size_t n = 0;
        while (p[n] && p[n] != '\n') n++;
        if (n >= sizeof linha) n = sizeof linha - 1;
        memcpy(linha, p, n);
        linha[n] = '\0';
        col = i / (por_col > 0 ? por_col : 1);
        lin = i % (por_col > 0 ? por_col : 1);
        {
            int titulo_secao = (linha[0] == '-' || linha[0] == '=');
            DrawText(linha, 40 + col * 570, 120 + lin * 26, 18,
                     titulo_secao ? COR_TOPO : COR_TEXTO);
        }
        p += n;
        if (*p == '\n') p++;
        i++;
    }

    DrawText("Relatório gravado em medicoes.log", 40, 656, 16, GRAY);
    if (botao((Rectangle){LARG - 260, ALT - 64, 240, 48}, "Voltar ao menu", 22, 1, COR_BOTAO)
        || IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_ESCAPE))
        tela = TELA_MENU;
}

/* ---------------- Historico ---------------- */

#define HIST_LINHAS 17

static void tela_historico(void)
{
    int total = historico_tamanho();
    int i;
    char nome[MAX_NOME + 1];
    int pts;
    int max_topo;

    barra_titulo("Histórico");

    if (botao((Rectangle){20, 76, 260, 42}, "Ordem alfabética (A)", 18, 1, COR_BOTAO)
        || IsKeyPressed(KEY_A)) {
        if (historico_ordenar(ORD_ALFABETICA)) {
            hist_modo = ORD_ALFABETICA; hist_topo = 0; hist_aviso[0] = '\0';
            log_atualizar(&g_met);
        } else snprintf(hist_aviso, sizeof hist_aviso, "Não foi possível ordenar.");
    }
    if (botao((Rectangle){296, 76, 300, 42}, "Pontuação decrescente (P)", 18, 1, COR_BOTAO)
        || IsKeyPressed(KEY_P)) {
        if (historico_ordenar(ORD_PONTUACAO)) {
            hist_modo = ORD_PONTUACAO; hist_topo = 0; hist_aviso[0] = '\0';
            log_atualizar(&g_met);
        } else snprintf(hist_aviso, sizeof hist_aviso, "Não foi possível ordenar.");
    }
    if (botao((Rectangle){LARG - 200, 76, 180, 42}, "Voltar", 20, 1, COR_BOTAO2)
        || IsKeyPressed(KEY_ESCAPE)) {
        tela = TELA_MENU;
        return;
    }

    total = historico_tamanho();   /* pode ter mudado apos ordenar */

    if (hist_aviso[0])
        DrawText(hist_aviso, 20, 128, 18, COR_TOPO);
    else if (hist_modo >= 0 && g_met.ord_valida[hist_modo])
        DrawText(TextFormat("%s: %d entradas ordenadas em %.6f s",
                            g_met.ord_algoritmo[0] ? g_met.ord_algoritmo : "Ordenação",
                            total, g_met.ord_tempo[hist_modo]), 20, 128, 18, COR_TEXTO);
    else
        DrawText("Escolha uma ordenação acima.", 20, 128, 18, GRAY);

    painel((Rectangle){20, 160, 1160, 500});

    if (hist_modo >= 0 && total > 0) {
        /* rolagem */
        max_topo = total - HIST_LINHAS;
        if (max_topo < 0) max_topo = 0;
        hist_topo -= (int)(GetMouseWheelMove() * 3);
        if (IsKeyPressed(KEY_PAGE_DOWN)) hist_topo += HIST_LINHAS;
        if (IsKeyPressed(KEY_PAGE_UP))   hist_topo -= HIST_LINHAS;
        if (IsKeyPressed(KEY_HOME))      hist_topo = 0;
        if (IsKeyPressed(KEY_END))       hist_topo = max_topo;
        if (IsKeyDown(KEY_DOWN)) hist_topo++;
        if (IsKeyDown(KEY_UP))   hist_topo--;
        if (hist_topo < 0) hist_topo = 0;
        if (hist_topo > max_topo) hist_topo = max_topo;

        DrawText("#", 40, 170, 18, GRAY);
        DrawText("Nome", 160, 170, 18, GRAY);
        DrawText("Pontos", 760, 170, 18, GRAY);
        for (i = 0; i < HIST_LINHAS && hist_topo + i < total; i++) {
            int y = 200 + i * 26;
            if (!historico_obter(hist_topo + i, nome, sizeof nome, &pts)) break;
            if (i % 2 == 0) DrawRectangle(24, y - 2, 1152, 26, (Color){245, 235, 215, 255});
            DrawText(TextFormat("%d", hist_topo + i + 1), 40, y, 18, COR_TEXTO);
            DrawText(nome, 160, y, 18, COR_TEXTO);
            DrawText(TextFormat("%d", pts), 760, y, 18, COR_TEXTO);
        }
        DrawText(TextFormat("Linhas %d a %d de %d   (roda do mouse / PgUp / PgDn / Home / End)",
                            hist_topo + 1,
                            hist_topo + HIST_LINHAS < total ? hist_topo + HIST_LINHAS : total,
                            total), 20, 672, 16, GRAY);
    } else if (hist_modo >= 0) {
        DrawText("Nenhuma partida registrada ainda.", 40, 180, 20, GRAY);
    }
}

/* ---------------- Laco principal ---------------- */

int ui_executar()
{
    InitWindow(LARG, ALT, "Dado Burger");

    /* ASCII + Latin-1 (cobre á é í ó ú â ê ô ã õ ç) */
    int cps[191];
    int ncps = 0;
    for (int c = 32; c <= 126; c++)  cps[ncps++] = c;
    for (int c = 160; c <= 255; c++) cps[ncps++] = c;
    g_fonte = LoadFontEx("assets/fontes/waffles.ttf", 32, cps, ncps);
    SetTextureFilter(g_fonte.texture, TEXTURE_FILTER_BILINEAR);
    carregar_assets();

    SetExitKey(KEY_NULL);          /* ESC nao fecha a janela; usamos para voltar */
    SetTargetFPS(60);

    while (!WindowShouldClose() && !sair) {
        BeginDrawing();
        ClearBackground(COR_FUNDO);
        switch (tela) {
        case TELA_MENU:       tela_menu();       break;
        case TELA_COMO_JOGAR: tela_como_jogar(); break;
        case TELA_NOME:       tela_nome();       break;
        case TELA_JOGO:       tela_jogo();       break;
        case TELA_RELATORIO:  tela_relatorio();  break;
        case TELA_HISTORICO:  tela_historico();  break;
        }
        EndDrawing();
    }
    UnloadFont(g_fonte);
    descarregar_assets();
    CloseWindow();
    return 0;
}
