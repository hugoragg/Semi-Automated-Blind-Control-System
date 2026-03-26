#include <xc.h>
#include "Pic32Ini.h"

#define PIN_PULSADOR_BAJADA 15

int main (void){

    int pulsador_bajada_act, pulsador_bajada_ant;
    ANSELA=0; // Deshabilitar entradas analogicas
    ANSELB=0; // Deshabilitar entradas analogicas
    ANSELC=0; // Deshabilitar entradas analogicas
    LATA=0;
    LATB=0;
    LATC=0XFF;
    TRISA=0X00; // Salida
    TRISB|=(1<<PIN_PULSADOR_BAJADA); // Entrada
    TRISC=0X00; // Salida

    pulsador_bajada_ant=(PORTB>>(PIN_PULSADOR_BAJADA))&0x01; // Guardar el estado anterior del pulsador
    while(1){
        pulsador_bajada_act=(PORTB>>(PIN_PULSADOR_BAJADA))&0x01; // Leer el estado actual del pulsador

        if (pulsador_bajada_act!=pulsador_bajada_ant && pulsador_bajada_act==0){
            LATC=~LATC; // Cambiar el estado de los LEDs
        }

        pulsador_bajada_ant=pulsador_bajada_act; // Guardar el estado anterior del pulsador
    }

    return 0;
}