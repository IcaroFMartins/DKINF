# Créditos — artes e sons do DKINF

**Autores: Ícaro Ferreira Martins e William Falenski.**

Toda a arte e todo o áudio deste jogo são **originais**, criados pelos
autores para este projeto. **Nenhum sprite ou som foi copiado do arcade
Donkey Kong da Nintendo nem baixado de qualquer fonte com direitos
autorais.**

## Sprites — `assets/sprites/`

Pixel art original dos autores, com grades de pixels definidas por eles e
exportada como PNG pelo script `tools/gerar_sprites.py` (biblioteca PIL).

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

## O que não foi usado

Nenhum sprite ou som da Nintendo ou de qualquer outra fonte externa foi
usado no jogo. Materiais de referência com direitos autorais que circularam
durante o desenvolvimento ficaram fora da versão final.
