#pragma once

#include <allegro5/allegro_font.h>

typedef struct LoopJogo {
    float delta;
    double tempoAntes;
} LoopJogo;

typedef struct Bolinha {

    float x;
    float y;
    float raio;
    ALLEGRO_COLOR cor;

    float vx;
    float vy;
    float atrito;
    float elasticidade;
    bool arrastando;

    float xa;
    float ya;
    float xOffset;
    float yOffset;

} Bolinha;

typedef struct MundoJogo {

    // controle do loop do jogo
    LoopJogo lj;

    // entidades
    Bolinha **bolinhas;
    int quantidadeBolinhas;
    int quantidadeMaximaBolinhas;

    Bolinha *bolinhaEmArraste;

    // "globais"
    float gravidade;

    ALLEGRO_DISPLAY *disp;
    ALLEGRO_FONT *fonte;

} MundoJogo;