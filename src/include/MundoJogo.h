#pragma once

#include <allegro5/allegro5.h>
#include "Tipos.h"

MundoJogo *criarMundoJogo( float gravidade, ALLEGRO_DISPLAY *disp );
void destruirMundoJogo( MundoJogo *mj );
void tratarEventosMundoJogo( MundoJogo *mj, ALLEGRO_EVENT *event );
void atualizarMundoJogo( MundoJogo *mj, float delta );
void desenharMundoJogo( MundoJogo *mj );
void adicionarBolinhaMundoJogo( MundoJogo *mj, float x, float y, float raio, float vx, float vy );
