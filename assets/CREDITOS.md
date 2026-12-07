# Créditos — artes e sons do DKINF

Toda a arte e todo o áudio deste jogo são **originais**, criados para este
projeto. **Nenhum sprite ou som foi copiado do arcade Donkey Kong da
Nintendo nem baixado de qualquer fonte com direitos autorais.**

## Sprites — `assets/sprites/`

Pixel art original, desenhada por nós (grids de pixels definidos à mão)
e gerada como PNG pelo script `tools/gerar_sprites.py` (biblioteca PIL).

- `heroi_parado.png`, `heroi_andando.png`, `heroi_pulo.png`,
  `heroi_escalada.png` — o herói: macacão vermelho, camisa azul e boné
  vermelho (personagem próprio, inspirado no gênero, sem copiar o Mario).
- `gorila.png`, `gorila_braco.png` — o gorila do topo, com animação de
  braço ao jogar barris.
- `princesa.png` — a princesa no topo de cada fase.
- `barril.png` — barril marrom.
- `chama.png` — inimigo (chama laranja) que patrulha as vigas.
- `martelo.png` — martelo, que dá 8 s de poder para quebrar barris e
  chamas.
- `moeda.png` — moeda dourada (+200 pontos).
- `fruta.png` — fruta (sprite gerado; reservado para uso futuro).
- `viga.png` — viga vermelha.
- `escada.png` — escada.

Licença: arte original deste projeto, livre para uso dentro do DKINF.

## Áudio — `assets/audio/`

Todos os sons foram **gerados por síntese** (ondas senoidais, quadradas e
dente-de-serra, com envelopes de volume) pelo script
`tools/gerar_audio.py` (biblioteca padrão do Python: `wave` + `math`).
Nenhum arquivo de áudio foi baixado de nenhuma fonte.

- `pulo.wav` (0,18 s) — pulo do jogador.
- `moeda.wav` (0,22 s) — pegar uma moeda.
- `martelo.wav` (0,16 s) — pegar o martelo / quebrar barril ou chama.
- `barril.wav` (0,12 s) — barril quicando ao cair na viga.
- `morte.wav` (0,65 s) — jogador perde uma vida.
- `vitoria.wav` (0,80 s) — fase concluída / vitória.
- `clique.wav` (0,06 s) — confirmação no menu.
- `musica.wav` (7,04 s, em loop) — música de fundo: melodia original em
  dó maior com baixo, composta para este projeto.

Formato: WAV mono, 22050 Hz, 16 bits. Licença: sons originais deste
projeto, livres para uso dentro do DKINF.

## O que NÃO foi usado

- Nada das pastas `DKINFsprites/` nem da branch `origin/bugsfuncionais`
  do repositório (sprites `DK_Arcade_*`, `mario_*`, `Pauline`,
  `Sound/*.wav`, `background/*`, `bonus/*`): são materiais extraídos do
  arcade da Nintendo, com direitos autorais, e foram deliberadamente
  descartados.
- Nenhum download de sprite ou som da Nintendo ou de qualquer outra
  fonte externa.
