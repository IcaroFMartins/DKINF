# DKINF — Donkey Kong INF

Jogo estilo Donkey Kong clássico (arcade, 1981), feito em **C com raylib**,
como trabalho de fim de semestre da UFRGS (Ciência da Computação).

**Autores: Ícaro Ferreira Martins e William Falenski.**

Suba pelas vigas e escadas, desvie dos barris jogados pelo gorila e das
chamas, pegue moedas e o martelo, e resgate a princesa no topo das 3 fases.

## Como compilar e rodar

Pré-requisitos: compilador C (gcc), `make` e a biblioteca **raylib 5.0**
(instalada em `/usr/local`, neste ambiente já está).

```bash
make        # compila e gera o executável ./jogo
./jogo      # roda o jogo
make clean  # apaga os .o e o executável
```

Os arquivos `*.o`, `jogo` e `ranking.bin` são gerados na compilação e não
vão para o GitHub (ver `.gitignore`).

## Gerar os sprites e sons

Os sprites (PNG) e os sons (WAV) foram criados pelos autores em scripts
próprios do projeto, que geram os arquivos finais. Depois de clonar o
repositório, rode:

```bash
python3 tools/gerar_sprites.py   # cria os PNGs em assets/sprites/
python3 tools/gerar_audio.py     # cria os WAVs em assets/audio/
```

Precisa do Python com `Pillow` instalado (`pip install pillow`). Sem rodar
esses dois comandos, o jogo abre sem as imagens e os sons.

## Como jogar

| Tecla | Ação |
|---|---|
| A / D ou setas ← → | andar |
| Espaço | pular (um pulo só) |
| W / S ou setas ↑ ↓ | subir e descer escadas |
| P ou Esc | pausar (menu: Continuar / Voltar ao Menu / Sair) |
| Enter / Espaço | confirmar no menu |

Regras:

- Você tem **3 vidas** e um **tempo limite** por fase (120 s; 100 s na fase 3).
- O gorila joga barris, que rolam pelas vigas e às vezes descem as escadas.
  Encostar num barril ou numa chama tira 1 vida.
- **Pular por cima de um barril: +100 pontos.** Moedas: **+200**.
- O **martelo** dura 8 s: com ele, quebrar barris e chamas dá **+300**.
- Chegar à princesa completa a fase: **+1000 pontos** e bônus de tempo
  (+10 por segundo restante). Passar a fase 3 é a vitória.
- Morreu? Você renasce no início da fase, com 2 s de invencibilidade.
- Pontuação no **Top 5** (arquivo `ranking.bin`): se entrar no Top 5, o
  jogo pede seu nome no game over ou na vitória.

Decisão de design (fiel ao clássico): **não há pulo duplo e não dá para
mudar de direção no ar** — o pulo segue a direção que o jogador já tinha.
Se quiser mudar isso depois, é só mexer em `atualizaJogador()` em
`player.c`.

## Estrutura do projeto

```
DKINF/
├── main.c / game.h     — estados do jogo (menu, jogando, pausa, fase
│                         concluída, game over, vitória), HUD, ranking
├── mapa.c / mapa.h     — carregamento e consulta dos mapas
├── player.c / player.h — movimento, gravidade, pulo e escadas
├── render.c / render.h — desenho da fase, dos sprites e do HUD
├── entidades.c / entidades.h — barris, inimigos (chamas), coletáveis,
│                         colisões, pontos e tempo da fase
├── assets.c / assets.h — carregamento de sprites e sons, música
├── ranking.c / ranking.h — Top 5 salvo em ranking.bin
├── mapa1.txt, mapa2.txt, mapa3.txt — as 3 fases (31×31 caracteres)
├── mapa.txt            — mapa antigo, não é mais usado
├── assets/
│   ├── sprites/        — PNGs de pixel art original (ver CREDITOS.md)
│   ├── audio/          — WAVs gerados por síntese (ver CREDITOS.md)
│   └── CREDITOS.md     — origem e licença de cada arte e som
├── tools/
│   ├── gerar_sprites.py — gera os sprites (PIL)
│   ├── gerar_audio.py   — gera os sons por síntese (wave + math)
│   └── gerar_mapas.py   — gera e valida os 3 mapas
└── Makefile
```

## Formato dos mapas

Cada mapa é um arquivo de texto 31×31. Caracteres:

| Caractere | Significado |
|---|---|
| `Z` | viga / parede (sólido) |
| `P` | posição inicial do jogador |
| `K` | gorila (joga os barris) |
| `F` | princesa / porta (objetivo da fase) |
| `E` | inimigo (chama, patrulha a viga) |
| `C` | moeda (+200) |
| `M` | martelo (8 s, quebra barris e chamas) |
| `S` / `D` / `H` | escada (base / topo / meio) |
| (espaço) | vazio |

## Funcionalidades implementadas

- **Três fases** com dificuldade crescente (fase 1: 1 chama, barris a cada
  3,0 s; fase 2: 2 chamas, 2,2 s; fase 3: 3 chamas, 1,6 s, 100 s).
  Concluir a fase 3 leva à tela de vitória.
- **Movimento do jogador** com gravidade, pulo único e sem controle no ar,
  seguindo o comportamento do arcade clássico.
- **Escadas funcionais** (`S`/`D`/`H`), com alinhamento à coluna da
  escada e saída no topo e na base da viga.
- **Donkey Kong no topo** jogando barris: rolam em zigue-zague pelas
  vigas, caem nas pontas e descem escadas às vezes (30%).
- **Princesa** no topo como objetivo de cada fase.
- **Inimigos (chamas)** patrulhando as vigas, invertendo a direção nas
  paredes e nas pontas das vigas.
- **HUD**: pontos, vidas, fase, tempo e indicador do martelo.
- **Ranking Top 5** com nome, salvo em `ranking.bin`.
- **Menu** (Novo Jogo / Como Jogar / Ranking / Sair), **pausa** (P/Esc)
  com Continuar / Voltar ao Menu / Sair, telas de **fase concluída**,
  **game over** e **vitória**.
- **Sprites e sons originais** (nada de retângulos coloridos e nada de
  material da Nintendo — ver `assets/CREDITOS.md`).

## Depuração

Para testar o jogo sem barris e sem inimigos (só andar, subir e chegar
à princesa), rode com a variável de ambiente:

```bash
DKINF_MODO_TESTE=1 ./jogo
```

## Autoria e créditos

- **Autores do projeto: Ícaro Ferreira Martins e William Falenski**,
  alunos de Ciência da Computação da UFRGS.
- Código do jogo, mapas, artes e sons: autoria dos autores do projeto.
  Detalhes de origem e licença das artes e dos sons em
  `assets/CREDITOS.md`.
- Biblioteca gráfica e de áudio: [raylib](https://www.raylib.com/) 5.0.
