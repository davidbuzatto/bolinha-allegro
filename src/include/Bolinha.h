#pragma once

#include <allegro5/allegro5.h>

#include "Tipos.h"

Bolinha* criarBolinha( float x, float y, float raio, float vx, float vy );
void destruirBolinha( Bolinha *bolinha );
void tratarEventosBolinha( Bolinha *bolinha, MundoJogo *mj, ALLEGRO_EVENT *event );
void atualizarBolinha( Bolinha *bolinha, MundoJogo *mj, float delta );
void desenharBolinha( Bolinha *bolinha );
