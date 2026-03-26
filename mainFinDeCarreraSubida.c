#include <xc.h>
#include "Pic32Ini.h"

#define FIN_CARRERA 10  // Usaremos RA10 para el sensor de fin de carrera

int main (void){
    int pulsador_ant, pulsador_act;
    

    ANSELB = 0;          // Configura todos los pines de PORTB como digitales
    LATA = 0;            // Pone todos los pines de PORTA en bajo
    LATB = 0;            // Pone todos los pines de PORTB en bajo
    LATC = 0xFF;         // Pone todos los pines de PORTC en bajo (apaga todos los LEDs)

    TRISA |= (1 << FIN_CARRERA);           // Configura todos los pines de PORTA como salidas
    TRISB =0;;  // Configura RB13 como entrada
    TRISC = 0;           // Configura todos los pines de PORTC como salidas

    // Leer el estado inicial del sensor
    pulsador_ant = (PORTA >> FIN_CARRERA) & 1;

    while(1){
        // Leer el estado actual del sensor
        pulsador_act = (PORTA >> FIN_CARRERA) & 1;

        if (pulsador_ant != pulsador_act) {  // Detectar cambio de estado
            if (pulsador_act == 0){          // Si se presiona el interruptor
                LATCCLR = 1 << 0; 
                LATCSET=1<<1; // Invierte el estado del LED conectado a RC0
            }
            else if (pulsador_act == 1){     // Si se suelta el interruptor
                LATCCLR = 1 << 1;    
                LATCSET=1<<0; // Invierte el estado del LED conectado a RC1
            }
            pulsador_ant = pulsador_act;     // Actualiza el estado anterior
        }
    }
    return 0;
}
