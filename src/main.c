/**
 * @file main.c
 * @author Prof. Dr. David Buzatto
 * @brief Testes Allegro 5 - Bolinha
 * 
 * @copyright Copyright (c) 2025
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include <allegro5/allegro5.h>
#include <allegro5/allegro_primitives.h>

#include "Tipos.h"
#include "MundoJogo.h"

#define LARGURA_JANELA 800
#define ALTURA_JANELA 600
#define GRAVIDADE 2000
#define FPS 60

static MundoJogo *mj;

int main( void ) {

    al_init();
    al_install_mouse();
    al_init_primitives_addon();

    srand( time( NULL ) );

    ALLEGRO_TIMER *timer = al_create_timer( 1.0 / FPS );
    ALLEGRO_EVENT_QUEUE *queue = al_create_event_queue();

    ALLEGRO_DISPLAY *disp = al_create_display( LARGURA_JANELA, ALTURA_JANELA );
    al_set_window_title( disp, "Testes Allegro 5 - Bolinha" );

    al_register_event_source( queue, al_get_mouse_event_source() );
    al_register_event_source( queue, al_get_display_event_source( disp ) );
    al_register_event_source( queue, al_get_timer_event_source( timer) );

    bool redraw = true;
    ALLEGRO_EVENT event;

    al_start_timer( timer );
    mj = criarMundoJogo( GRAVIDADE, disp );

    while( true ) {

        al_wait_for_event( queue, &event );

        if ( event.type == ALLEGRO_EVENT_TIMER ) {
            redraw = true;
        } else if ( event.type == ALLEGRO_EVENT_DISPLAY_CLOSE ) {
            break;
        } else {
            tratarEventosMundoJogo( mj, &event ); 
        }

        if( redraw && al_is_event_queue_empty( queue ) ) {

            double tempoAtual = al_get_time();
            mj->lj.delta = (float) ( tempoAtual - mj->lj.tempoAntes );
            mj->lj.tempoAntes = tempoAtual;

            atualizarMundoJogo( mj, mj->lj.delta );
            desenharMundoJogo( mj );
            al_flip_display();

            redraw = false;

        }

    }

    al_destroy_display( disp );
    al_destroy_timer( timer );
    al_destroy_event_queue( queue );

    destruirMundoJogo( mj );

    return 0;

}
