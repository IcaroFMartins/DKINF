#include <stdio.h>
#include "assets.h"

/* Toca um som somente se o áudio foi inicializado e o som carregou. */
void tocarSom(Sound som, bool ok) {
    if (ok && som.frameCount > 0) PlaySound(som);
}

static Texture2D carregaTextura(const char *caminho, bool *ok) {
    if (FileExists(caminho)) return LoadTexture(caminho);
    printf("Aviso: sprite não encontrado: %s\n", caminho);
    *ok = false;
    return (Texture2D){0};
}

static Sound carregaSom(const char *caminho, bool *ok) {
    if (FileExists(caminho)) return LoadSound(caminho);
    printf("Aviso: som não encontrado: %s\n", caminho);
    *ok = false;
    return (Sound){0};
}

Assets carregaAssets(void) {
    Assets a = {0};
    a.carregado = true;
    a.audioOk = true;

    a.heroiParado = carregaTextura("assets/sprites/heroi_parado.png", &a.carregado);
    a.heroiAndando = carregaTextura("assets/sprites/heroi_andando.png", &a.carregado);
    a.heroiPulo = carregaTextura("assets/sprites/heroi_pulo.png", &a.carregado);
    a.heroiEscalada = carregaTextura("assets/sprites/heroi_escalada.png", &a.carregado);
    a.gorila = carregaTextura("assets/sprites/gorila.png", &a.carregado);
    a.gorilaBraco = carregaTextura("assets/sprites/gorila_braco.png", &a.carregado);
    a.princesa = carregaTextura("assets/sprites/princesa.png", &a.carregado);
    a.barril = carregaTextura("assets/sprites/barril.png", &a.carregado);
    a.chama = carregaTextura("assets/sprites/chama.png", &a.carregado);
    a.martelo = carregaTextura("assets/sprites/martelo.png", &a.carregado);
    a.moeda = carregaTextura("assets/sprites/moeda.png", &a.carregado);
    a.fruta = carregaTextura("assets/sprites/fruta.png", &a.carregado);
    a.viga = carregaTextura("assets/sprites/viga.png", &a.carregado);
    a.escada = carregaTextura("assets/sprites/escada.png", &a.carregado);

    InitAudioDevice();
    if (!IsAudioDeviceReady()) {
        printf("Aviso: dispositivo de áudio indisponível; jogo sem som.\n");
        a.audioOk = false;
        return a;
    }
    a.somPulo = carregaSom("assets/audio/pulo.wav", &a.audioOk);
    a.somMoeda = carregaSom("assets/audio/moeda.wav", &a.audioOk);
    a.somMorte = carregaSom("assets/audio/morte.wav", &a.audioOk);
    a.somMartelo = carregaSom("assets/audio/martelo.wav", &a.audioOk);
    a.somVitoria = carregaSom("assets/audio/vitoria.wav", &a.audioOk);
    a.somBarril = carregaSom("assets/audio/barril.wav", &a.audioOk);
    a.somClique = carregaSom("assets/audio/clique.wav", &a.audioOk);
    if (FileExists("assets/audio/musica.wav")) {
        a.musica = LoadMusicStream("assets/audio/musica.wav");
        SetMusicVolume(a.musica, 0.35f);
        PlayMusicStream(a.musica);
    } else {
        printf("Aviso: música não encontrada: assets/audio/musica.wav\n");
    }
    return a;
}

void descarregaAssets(Assets *assets) {
    if (assets->carregado) {
        UnloadTexture(assets->heroiParado);
        UnloadTexture(assets->heroiAndando);
        UnloadTexture(assets->heroiPulo);
        UnloadTexture(assets->heroiEscalada);
        UnloadTexture(assets->gorila);
        UnloadTexture(assets->gorilaBraco);
        UnloadTexture(assets->princesa);
        UnloadTexture(assets->barril);
        UnloadTexture(assets->chama);
        UnloadTexture(assets->martelo);
        UnloadTexture(assets->moeda);
        UnloadTexture(assets->fruta);
        UnloadTexture(assets->viga);
        UnloadTexture(assets->escada);
    }
    if (assets->audioOk) {
        UnloadMusicStream(assets->musica);
        UnloadSound(assets->somPulo);
        UnloadSound(assets->somMoeda);
        UnloadSound(assets->somMorte);
        UnloadSound(assets->somMartelo);
        UnloadSound(assets->somVitoria);
        UnloadSound(assets->somBarril);
        UnloadSound(assets->somClique);
        CloseAudioDevice();
    }
}
