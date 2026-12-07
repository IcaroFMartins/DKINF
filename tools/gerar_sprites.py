#!/usr/bin/env python3
"""Gera os sprites ORIGINAIS do DKINF (pixel art própria, desenhada aqui).

Nenhum sprite foi copiado do arcade da Nintendo nem de qualquer outro
jogo: cada desenho abaixo é uma grade de caracteres criada para este
projeto. O herói usa macacão vermelho e boné vermelho; o gorila é um
gorila genérico marrom; a princesa é uma figura original de vestido rosa.
Saída: assets/sprites/*.png com fundo transparente.
Uso: python3 tools/gerar_sprites.py
"""
import os
from PIL import Image

OUT = os.path.join(os.path.dirname(__file__), "..", "assets", "sprites")

PAL = {
    ".": None,          # transparente
    "R": (214, 48, 49),    # vermelho (macacão / boné)
    "r": (150, 30, 32),    # vermelho escuro
    "B": (52, 92, 198),    # azul (camisa)
    "S": (255, 205, 160),  # pele
    "s": (232, 170, 120),  # pele sombra
    "K": (30, 30, 34),     # preto (cabelo / contorno)
    "W": (245, 245, 240),  # branco (olhos / camisa)
    "E": (40, 90, 200),    # azul olhos
    "Y": (255, 214, 64),   # amarelo (botões / moeda)
    "O": (255, 140, 40),   # laranja (chama)
    "o": (255, 90, 30),    # laranja escuro
    "G": (120, 72, 40),    # marrom (gorila / barril)
    "g": (88, 52, 28),     # marrom escuro
    "T": (220, 180, 140),  # bege (rosto/bruço do gorila)
    "P": (255, 150, 190),  # rosa (vestido)
    "p": (220, 100, 150),  # rosa escuro
    "L": (255, 230, 120),  # loiro
    "N": (150, 100, 60),   # marrom claro (madeira)
    "n": (110, 70, 35),    # marrom madeira escuro
    "C": (200, 200, 205),  # cinza (martelo)
    "c": (120, 120, 130),  # cinza escuro
    "V": (90, 160, 90),    # verde (folha)
    "M": (160, 60, 140),   # magenta (fruta)
}

# Cada sprite é uma lista de 20 strings de 20 caracteres.
HEROI_PARADO = [
    "......RRRRRR......",
    ".....RRRRRRRR.....",
    ".....RRRRRRRR.....",
    ".....SSSSSSSS.....",
    ".....SESSSESS.....",
    ".....SSSSSSSS.....",
    "......KKKKKK......",
    "......SSSSSS......",
    ".....BBBBBBBB.....",
    "....BBBBBBBBBB....",
    "....BRRRRRRRRB....",
    "....BRRYRRYRRB....",
    "....BRRRRRRRRB....",
    ".....RRRRRRRR.....",
    ".....RRRRRRRR.....",
    ".....RRR..RRR.....",
    ".....RRR..RRR.....",
    ".....RRR..RRR.....",
    "....KKKK..KKKK....",
    "....KKKK..KKKK....",
]

HEROI_ANDANDO = [
    "......RRRRRR......",
    ".....RRRRRRRR.....",
    ".....RRRRRRRR.....",
    ".....SSSSSSSS.....",
    ".....SESSSESS.....",
    ".....SSSSSSSS.....",
    "......KKKKKK......",
    "......SSSSSS......",
    ".....BBBBBBBB.....",
    "....BBBBBBBBBB....",
    "....BRRRRRRRRB....",
    "....BRRYRRYRRB....",
    "....BRRRRRRRRB....",
    ".....RRRRRRRR.....",
    ".....RRRRRRRR.....",
    "....RRRR...RRR....",
    "....RRR.....RR....",
    "....RR.......RR...",
    "....KKK......KKK..",
    "....KKK......KKK..",
]

HEROI_PULO = [
    "......RRRRRR......",
    ".....RRRRRRRR.....",
    ".....RRRRRRRR.....",
    ".....SSSSSSSS.....",
    ".....SESSSESS.....",
    ".....SSSSSSSS.....",
    "......KKKKKK......",
    "......SSSSSS......",
    ".....BBBBBBBB.....",
    "....BBBBBBBBBB....",
    "....BRRRRRRRRB....",
    "....BRRYRRYRRB....",
    "....BRRRRRRRRB....",
    ".....RRRRRRRR.....",
    "....RRRRRRRRRR....",
    "....RRR....RRR....",
    "....RRR....RRR....",
    "...KKK......KKK...",
    "...KKK......KKK...",
    "..................",
]

HEROI_ESCALADA = [
    "......RRRRRR......",
    ".....RRRRRRRR.....",
    ".....RRRRRRRR.....",
    ".....SSSSSSSS.....",
    ".....SESSSESS.....",
    ".....SSSSSSSS.....",
    "......KKKKKK......",
    "......SSSSSS......",
    "....BBBBBBBBBB....",
    "...BBBBBBBBBBBB...",
    "...BBRRRRRRRRBB...",
    "...BBRRYRRYRRBB...",
    "....BRRRRRRRRB....",
    ".....RRRRRRRR.....",
    ".....RRR..RRR.....",
    ".....RRR..RRR.....",
    ".....RRR..RRR.....",
    "....KKKK..KKKK....",
    "....KKKK..KKKK....",
    "..................",
]

# Gorila: grade 20x20, desenhada em 40x40 na tela.
GORILA = [
    "....GGGG....GGGG....",
    "...GGGGGG..GGGGGG...",
    "...GGGGGGGGGGGGGG...",
    "...GGTTTTTTTTTTGG...",
    "...GGTTTTTTTTTTGG...",
    "...GGTTKKTTKKTTGG...",
    "...GGTTTTTTTTTTGG...",
    "...GGTTsTTTTsTTGG...",
    "....GGTTTTTTTTGG....",
    "...GGGGGGGGGGGGGG...",
    "..GGGGGGGGGGGGGGGG..",
    "..GGGGGGGGGGGGGGGG..",
    "..GGGGTTTTTTGGGGGG..",
    "..GGGGTTTTTTGGGGGG..",
    "..GGGGTTTTTTGGGGGG..",
    "..GGGGGGGGGGGGGGGG..",
    "..GGGGGGGGGGGGGGGG..",
    "...GGGG....GGGG.....",
    "...GGGG....GGGG.....",
    "...gggg....gggg.....",
]

GORILA_BRACO = [
    "....GGGG....GGGG....",
    "...GGGGGG..GGGGGG...",
    "...GGGGGGGGGGGGGG...",
    "...GGTTTTTTTTTTGG...",
    "...GGTTTTTTTTTTGG...",
    "...GGTTKKTTKKTTGG...",
    "...GGTTTTTTTTTTGG...",
    "...GGTTsTTTTsTTGG...",
    "....GGTTTTTTTTGG....",
    "...GGGGGGGGGGGGGG...",
    "..GGGGGGGGGGGGGGGG..",
    ".GGGGGGGGGGGGGGGGGG.",
    ".GGGGGTTTTTTGGGGGGG.",
    ".GGGGGTTTTTTGGGGGGG.",
    ".GGGGGTTTTTTGGGGGGG.",
    "..GGGGGGGGGGGGGGGG..",
    "..GGGGGGGGGGGGGGGG..",
    "...GGGG....GGGG.....",
    "...GGGG....GGGG.....",
    "...gggg....gggg.....",
]

PRINCESA = [
    "........YY........",
    ".......YYYY.......",
    "......LLLLLL......",
    ".....LLLLLLLL.....",
    ".....LLSSSSLL.....",
    ".....LSESSSEL.....",
    ".....LSSSSSSL.....",
    "......SSSSSS......",
    ".......SSSS.......",
    "......PPPPPP......",
    ".....PPPPPPPP.....",
    "....PPPPPPPPPP....",
    "....PPpPPPPpPP....",
    "...PPPPPPPPPPPP...",
    "...PPPPPPPPPPPP...",
    "..PPPPPPPPPPPPPP..",
    "..PPPPPPPPPPPPPP..",
    "..pPPPPPPPPPPPPp..",
    "..................",
    "..................",
]

BARRIL = [
    "..................",
    ".....NNNNNNNN.....",
    "....NNNNNNNNNN....",
    "...NNnnNNNNnnNN...",
    "...NNNNNNNNNNNN...",
    "...NNnNNNNNNnNN...",
    "...NNNNNNNNNNNN...",
    "...NNnnNNNNnnNN...",
    "...NNNNNNNNNNNN...",
    "...NNnNNNNNNnNN...",
    "...NNNNNNNNNNNN...",
    "...NNnnNNNNnnNN...",
    "...NNNNNNNNNNNN...",
    "...NNnNNNNNNnNN...",
    "....NNNNNNNNNN....",
    ".....NNNNNNNN.....",
    "..................",
    "..................",
    "..................",
    "..................",
]

CHAMA = [
    ".........O........",
    "........OOO.......",
    "........OOO.......",
    ".......OOOOO......",
    ".......OOYOO......",
    "......OOYYYOO.....",
    "......OYYYYYO.....",
    ".....OOYYYYYOO....",
    ".....OYYYYYYYO....",
    ".....OYYoYYYOO....",
    "....OOYYYYYYOOO...",
    "....OOYoYYYYOO....",
    "....OOOOOOOOOO....",
    ".....OOOOOOOO.....",
    "......OOOOOO......",
    ".......OOOO.......",
    "..................",
    "..................",
    "..................",
    "..................",
]

MARTELO = [
    "..................",
    "....CCCCCCCCCC....",
    "....CccccccccC....",
    "....CCCCCCCCCC....",
    "....CccccccccC....",
    "....CCCCCCCCCC....",
    ".........NN.......",
    ".........NN.......",
    ".........NN.......",
    ".........NN.......",
    ".........NN.......",
    ".........NN.......",
    ".........NN.......",
    ".........NN.......",
    ".........NN.......",
    ".........NN.......",
    ".........NN.......",
    ".........nn.......",
    "..................",
    "..................",
]

# A moeda é desenhada por código (círculo dourado) na função desenhar_moeda().
FRUTA = [
    "..........V.......",
    ".........VVV......",
    "........VV........",
    "......MMMMMM......",
    ".....MMMMMMMM.....",
    "....MMMMMMMMMM....",
    "....MMMMMMMMMM....",
    "....MMMpMMMMMM....",
    "....MMMMMMMMMM....",
    ".....MMMMMMMM.....",
    "......MMMMMM......",
    ".......MMMM.......",
    "..................",
    "..................",
    "..................",
    "..................",
    "..................",
    "..................",
    "..................",
    "..................",
]

VIGA = [
    "rrrrrrrrrrrrrrrrrrrr",
    "RrrrrrrrrrrrrrrrrrrR",
    "RRRRRRRRRRRRRRRRRRRR",
    "rrrrrrrrrrrrrrrrrrrr",
    "RRRRRRRRRRRRRRRRRRRR",
    "rrrrrrrrrrrrrrrrrrrr",
    "RRRRRRRRRRRRRRRRRRRR",
    "rrrrrrrrrrrrrrrrrrrr",
    "RRRRRRRRRRRRRRRRRRRR",
    "rrrrrrrrrrrrrrrrrrrr",
    "RRRRRRRRRRRRRRRRRRRR",
    "rrrrrrrrrrrrrrrrrrrr",
    "RRRRRRRRRRRRRRRRRRRR",
    "rrrrrrrrrrrrrrrrrrrr",
    "RRRRRRRRRRRRRRRRRRRR",
    "rrrrrrrrrrrrrrrrrrrr",
    "RRRRRRRRRRRRRRRRRRRR",
    "rrrrrrrrrrrrrrrrrrrr",
    "RRRRRRRRRRRRRRRRRRRR",
    "rrrrrrrrrrrrrrrrrrrr",
]

ESCADA = [
    "NN..............NN",
    "NN..............NN",
    "NNNNNNNNNNNNNNNNNN",
    "NN..............NN",
    "NN..............NN",
    "NNNNNNNNNNNNNNNNNN",
    "NN..............NN",
    "NN..............NN",
    "NNNNNNNNNNNNNNNNNN",
    "NN..............NN",
    "NN..............NN",
    "NNNNNNNNNNNNNNNNNN",
    "NN..............NN",
    "NN..............NN",
    "NNNNNNNNNNNNNNNNNN",
    "NN..............NN",
    "NN..............NN",
    "NNNNNNNNNNNNNNNNNN",
    "NN..............NN",
    "NN..............NN",
]


def desenhar_grade(grid, escala=1):
    h = len(grid)
    w = max(len(l) for l in grid)
    img = Image.new("RGBA", (w * escala, h * escala), (0, 0, 0, 0))
    px = img.load()
    for y, linha in enumerate(grid):
        for x, ch in enumerate(linha):
            cor = PAL.get(ch)
            if cor is None:
                continue
            for dy in range(escala):
                for dx in range(escala):
                    px[x * escala + dx, y * escala + dy] = cor + (255,)
    return img


def desenhar_moeda():
    img = Image.new("RGBA", (20, 20), (0, 0, 0, 0))
    px = img.load()
    for y in range(20):
        for x in range(20):
            dx, dy = x - 9.5, y - 9.5
            d = (dx * dx + dy * dy) ** 0.5
            if d <= 8:
                if d > 6.5:
                    px[x, y] = (200, 150, 20, 255)
                else:
                    px[x, y] = (255, 214, 64, 255)
    # estrela / brilho no meio
    for (x, y) in [(9, 5), (9, 6), (8, 7), (9, 7), (10, 7), (9, 8), (9, 9),
                   (8, 11), (9, 11), (10, 11), (9, 12), (9, 13), (9, 14)]:
        px[x, y] = (200, 150, 20, 255)
    return img


def main():
    os.makedirs(OUT, exist_ok=True)
    sprites = {
        "heroi_parado.png": desenhar_grade(HEROI_PARADO),
        "heroi_andando.png": desenhar_grade(HEROI_ANDANDO),
        "heroi_pulo.png": desenhar_grade(HEROI_PULO),
        "heroi_escalada.png": desenhar_grade(HEROI_ESCALADA),
        "gorila.png": desenhar_grade(GORILA, escala=2),
        "gorila_braco.png": desenhar_grade(GORILA_BRACO, escala=2),
        "princesa.png": desenhar_grade(PRINCESA),
        "barril.png": desenhar_grade(BARRIL),
        "chama.png": desenhar_grade(CHAMA),
        "martelo.png": desenhar_grade(MARTELO),
        "moeda.png": desenhar_moeda(),
        "fruta.png": desenhar_grade(FRUTA),
        "viga.png": desenhar_grade(VIGA),
        "escada.png": desenhar_grade(ESCADA),
    }
    for nome, img in sprites.items():
        caminho = os.path.join(OUT, nome)
        img.save(caminho)
        print("gerado:", caminho, img.size)


if __name__ == "__main__":
    main()
