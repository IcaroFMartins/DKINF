#!/usr/bin/env python3
"""Gera mapa1.txt, mapa2.txt e mapa3.txt do DKINF (31x31).

Layout (igual nas 3 fases, com variações de escadas/inimigos):
- Linhas de vigas (Z): 4 (topo), 9, 14, 19, 24 e 29 (chão).
- Cada viga tem uma abertura de 3 colunas numa ponta; os barris caem por ela.
- Escadas (D no topo, H no meio, S embaixo) ligam vigas vizinhas.
- 'K' = gorila (topo, sobre a viga 4); 'F' = princesa (objetivo, na viga 4).
- 'P' = início do jogador (sobre o chão); 'E' = inimigo em patrulha;
  'C' = moeda; 'M' = martelo.
Uso: python3 tools/gerar_mapas.py
"""
import os

OUT = os.path.normpath(os.path.join(os.path.dirname(__file__), ".."))
NLIN = NCOL = 31
VIGAS = [4, 9, 14, 19, 24, 29]


def mapa_base(aberturas, escadas):
    """aberturas: {linha_viga: 'E'|'D'} (lado da abertura: esquerda/direita).
    escadas: lista de colunas, uma por vão entre vigas consecutivas."""
    g = [[" "] * NCOL for _ in range(NLIN)]
    for r in range(NLIN):
        g[r][0] = "Z"
        g[r][NCOL - 1] = "Z"
    for c in range(NCOL):
        g[0][c] = "Z"
        g[NLIN - 1][c] = "Z"
    for v in VIGAS:
        for c in range(1, NCOL - 1):
            g[v][c] = "Z"
        if aberturas.get(v) == "D":      # abertura à direita
            for c in range(27, 30):
                g[v][c] = " "
        elif aberturas.get(v) == "E":    # abertura à esquerda
            for c in range(1, 4):
                g[v][c] = " "
    for i, col in enumerate(escadas):
        cima, baixo = VIGAS[i], VIGAS[i + 1]
        for r in range(cima + 1, baixo):
            g[r][col] = "H"
        g[cima + 1][col] = "D"
        g[baixo - 1][col] = "S"
    return g


def por(g, r, c, ch):
    assert 0 <= r < NLIN and 0 <= c < NCOL, (r, c, ch)
    assert g[r][c] == " ", f"celula ocupada em ({r},{c}): {g[r][c]!r} ao por {ch!r}"
    g[r][c] = ch


def validar(g, nome):
    assert len(g) == NLIN, nome
    for i, linha in enumerate(g):
        assert len(linha) == NCOL, f"{nome} linha {i}: {len(linha)} colunas"
    # jogador, gorila e princesa presentes
    texto = ["".join(l) for l in g]
    assert sum(l.count("P") for l in texto) == 1, nome
    assert sum(l.count("K") for l in texto) == 1, nome
    assert sum(l.count("F") for l in texto) == 1, nome
    # escadas: cada vão tem exatamente uma coluna de escada ligando as vigas
    for i in range(len(VIGAS) - 1):
        cima, baixo = VIGAS[i], VIGAS[i + 1]
        cols = [c for c in range(NCOL)
                if all(g[r][c] in "SDH" for r in range(cima + 1, baixo))]
        assert len(cols) == 1, f"{nome}: vão {cima}-{baixo} tem escadas em {cols}"
    print("mapa válido:", nome)


def escrever(nome, g):
    validar(g, nome)
    caminho = os.path.join(OUT, nome)
    with open(caminho, "w") as f:
        f.write("\n".join("".join(l) for l in g) + "\n")
    print("escrito:", caminho)


def main():
    # ---- Fase 1: fácil ----
    g = mapa_base({4: "D", 9: "D", 14: "E", 19: "D", 24: "E"}, [24, 6, 24, 6, 24])
    por(g, 2, 3, "K")
    por(g, 3, 26, "F")
    por(g, 28, 3, "P")
    por(g, 13, 15, "E")
    por(g, 8, 12, "C")
    por(g, 13, 22, "C")
    por(g, 23, 18, "C")
    por(g, 13, 5, "M")
    escrever("mapa1.txt", g)

    # ---- Fase 2: média (escadas em outras colunas, 2 inimigos) ----
    g = mapa_base({4: "E", 9: "E", 14: "D", 19: "E", 24: "D"}, [8, 22, 8, 22, 8])
    por(g, 2, 26, "K")
    por(g, 3, 4, "F")
    por(g, 28, 27, "P")
    por(g, 13, 10, "E")
    por(g, 18, 20, "E")
    por(g, 8, 20, "C")
    por(g, 13, 5, "C")
    por(g, 18, 12, "C")
    por(g, 23, 24, "C")
    por(g, 18, 24, "M")
    por(g, 28, 10, "C")
    escrever("mapa2.txt", g)

    # ---- Fase 3: difícil (3 inimigos, escadas centrais) ----
    g = mapa_base({4: "D", 9: "D", 14: "E", 19: "D", 24: "E"}, [12, 18, 12, 18, 12])
    por(g, 2, 3, "K")
    por(g, 3, 26, "F")
    por(g, 28, 15, "P")
    por(g, 8, 8, "E")
    por(g, 13, 22, "E")
    por(g, 23, 10, "E")
    por(g, 8, 20, "C")
    por(g, 13, 6, "C")
    por(g, 18, 16, "C")
    por(g, 23, 24, "C")
    por(g, 8, 14, "M")
    por(g, 23, 5, "M")
    escrever("mapa3.txt", g)


if __name__ == "__main__":
    main()
