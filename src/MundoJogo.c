#include <stdlib.h>

#include <allegro5/allegro5.h>
#include <allegro5/allegro_font.h>

#include "Bolinha.h"
#include "MundoJogo.h"
#include "Tipos.h"

MundoJogo *criarMundoJogo( float gravidade, ALLEGRO_DISPLAY *disp ) {

    MundoJogo *novoMJ = (MundoJogo*) malloc( sizeof( MundoJogo ) );

    *novoMJ = (MundoJogo) {0};

    novoMJ->lj = (LoopJogo) {
        .delta = 0,
        .tempoAntes = 0,
    };

    novoMJ->quantidadeMaximaBolinhas = 100;
    novoMJ->quantidadeBolinhas = 0;
    novoMJ->bolinhas = (Bolinha**) malloc( sizeof( Bolinha* ) * novoMJ->quantidadeMaximaBolinhas );

    adicionarBolinhaMundoJogo( 
        novoMJ, 
        400, 
        225, 
        50, 
        200, 
        200
    );

    novoMJ->gravidade = gravidade;
    novoMJ->disp = disp;
    novoMJ->fonte = al_create_builtin_font();

    return novoMJ;

}

void destruirMundoJogo( MundoJogo *mj ) {

    al_destroy_font( mj->fonte );

    for ( int i = 0; i < mj->quantidadeBolinhas; i++ ) {
        destruirBolinha( mj->bolinhas[i] );
    }
    free( mj->bolinhas );
    free( mj );

}

void tratarEventosMundoJogo( MundoJogo *mj, ALLEGRO_EVENT *event ) {

    if ( event->type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN && event->mouse.button == ALLEGRO_MOUSE_BUTTON_RIGHT ) {
        adicionarBolinhaMundoJogo( 
            mj, 
            event->mouse.x, 
            event->mouse.y, 
            20 + rand() % 31, 
            ( 100 + rand() % 101 ) * ( rand() % 2 == 0 ? -1 : 1 ),
            ( 100 + rand() % 101 ) * ( rand() % 2 == 0 ? -1 : 1 )
        );
    }

    if ( event->type == ALLEGRO_EVENT_MOUSE_AXES ) {
        mj->gravidade += 100 * event->mouse.dz;
    }

    for ( int i = mj->quantidadeBolinhas - 1; i >= 0; i-- ) {
        tratarEventosBolinha( mj->bolinhas[i], mj, event );
    }

}

void atualizarMundoJogo( MundoJogo *mj, float delta ) {
    for ( int i = 0; i < mj->quantidadeBolinhas; i++ ) {
        atualizarBolinha( mj->bolinhas[i], mj, delta );
    }
}

void desenharMundoJogo( MundoJogo *mj ) {
    
    al_clear_to_color( al_map_rgb( 255, 255, 255 ) );

    for ( int i = 0; i < mj->quantidadeBolinhas; i++ ) {
        desenharBolinha( mj->bolinhas[i] );
    }

    al_draw_textf( mj->fonte, al_map_rgb( 0, 0, 0 ), 10, 10, 0, "FPS: %.3f", 1.0f / mj->lj.delta );
    al_draw_textf( mj->fonte, al_map_rgb( 0, 0, 0 ), 10, 30, 0, "Delta: %.3f", mj->lj.delta );
    al_draw_textf( mj->fonte, al_map_rgb( 0, 0, 0 ), 10, 50, 0, "Gravidade: %.2f", mj->gravidade );

}

void adicionarBolinhaMundoJogo( MundoJogo *mj, float x, float y, float raio, float vx, float vy ) {
    if ( mj->quantidadeBolinhas < mj->quantidadeMaximaBolinhas ) {
        mj->bolinhas[mj->quantidadeBolinhas] = criarBolinha( x, y, raio, vx, vy );
        (mj->quantidadeBolinhas)++;
    }
}