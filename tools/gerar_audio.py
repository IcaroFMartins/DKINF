#!/usr/bin/env python3
"""Gera os áudios ORIGINAIS do DKINF por síntese (ondas senoidais/quadradas).

Nenhum som foi extraído do arcade da Nintendo nem baixado de qualquer
jogo: todos os efeitos e a música foram sintetizados aqui com Python
(módulo wave + math). Licença: os arquivos gerados são obra original
deste projeto, livres para uso no trabalho da UFRGS.
Saída: assets/audio/*.wav (mono, 22050 Hz, 16 bits).
Uso: python3 tools/gerar_audio.py
"""
import math
import os
import struct
import wave

OUT = os.path.join(os.path.dirname(__file__), "..", "assets", "audio")
SR = 22050


def amostras_sen(freq_ini, freq_fim, dur, vol=0.5, forma="seno"):
    n = int(SR * dur)
    out = []
    fase = 0.0
    for i in range(n):
        t = i / SR
        freq = freq_ini + (freq_fim - freq_ini) * (t / dur)
        fase += 2 * math.pi * freq / SR
        if forma == "quadrada":
            v = 1.0 if math.sin(fase) >= 0 else -1.0
        elif forma == "serra":
            v = 2 * ((fase / (2 * math.pi)) % 1.0) - 1.0
        else:
            v = math.sin(fase)
        env = min(1.0, i / (SR * 0.01)) * (1.0 - t / dur) ** 1.5
        out.append(max(-1.0, min(1.0, v * vol * env)))
    return out


def notas(notas_freq, dur_nota, vol=0.4, forma="quadrada"):
    out = []
    for f in notas_freq:
        out.extend(amostras_sen(f, f, dur_nota, vol, forma))
    return out


def salvar(nome, amostras):
    os.makedirs(OUT, exist_ok=True)
    caminho = os.path.join(OUT, nome)
    with wave.open(caminho, "wb") as w:
        w.setnchannels(1)
        w.setsampwidth(2)
        w.setframerate(SR)
        frames = b"".join(
            struct.pack("<h", int(max(-1.0, min(1.0, a)) * 32767))
            for a in amostras
        )
        w.writeframes(frames)
    print("gerado:", caminho, f"{len(amostras) / SR:.2f}s")


def main():
    # Pulo: subida rápida de tom.
    salvar("pulo.wav", amostras_sen(280, 760, 0.18, 0.45, "quadrada"))
    # Moeda: duas notas agudas.
    salvar("moeda.wav", notas([1318.5, 1760.0], 0.11, 0.4, "seno"))
    # Morte: descida longa.
    salvar("morte.wav", amostras_sen(420, 70, 0.65, 0.5, "serra"))
    # Martelo: pancada grave + ruído curto (aproximado por serra grave).
    salvar("martelo.wav", amostras_sen(180, 60, 0.16, 0.6, "serra"))
    # Vitória: arpejo ascendente.
    salvar("vitoria.wav", notas([523.25, 659.25, 783.99, 1046.5, 1318.5], 0.16, 0.4, "quadrada"))
    # Barril quicando: grave curto.
    salvar("barril.wav", amostras_sen(140, 70, 0.12, 0.5, "seno"))
    # Clique de menu: blip curto.
    salvar("clique.wav", amostras_sen(880, 880, 0.06, 0.35, "seno"))
    # Música de fundo: melodia original em Dó maior, 8 compassos, loop.
    # (notas em Hz; 0 = pausa)
    melodia = [
        523.25, 659.25, 783.99, 659.25, 880.0, 783.99, 659.25, 523.25,
        587.33, 698.46, 880.0, 698.46, 783.99, 659.25, 587.33, 0,
        523.25, 659.25, 783.99, 1046.5, 783.99, 659.25, 587.33, 659.25,
        698.46, 659.25, 587.33, 523.25, 587.33, 0, 392.0, 0,
    ]
    baixo = [
        130.81, 0, 196.0, 0, 130.81, 0, 196.0, 0,
        146.83, 0, 220.0, 0, 146.83, 0, 220.0, 0,
        130.81, 0, 196.0, 0, 130.81, 0, 196.0, 0,
        174.61, 0, 196.0, 0, 130.81, 0, 98.0, 0,
    ]
    dur = 0.22
    musica = []
    for nota_m, nota_b in zip(melodia, baixo):
        trecho_m = amostras_sen(nota_m, nota_m, dur, 0.22, "quadrada") if nota_m else [0.0] * int(SR * dur)
        trecho_b = amostras_sen(nota_b, nota_b, dur, 0.30, "seno") if nota_b else [0.0] * int(SR * dur)
        musica.extend([m + b for m, b in zip(trecho_m, trecho_b)])
    salvar("musica.wav", musica)


if __name__ == "__main__":
    main()
