//Esta modulo gestiona el funcionamiento de los LEDs nada más, actualiza los cambios cada medio segundo, y los LEDs parapadean a 2Hz

#include <xc.h>
#include "Timer4.h"

#define CERRADO 0
#define ABRIENDO 1
#define ABIERTO 2
#define CERRANDO 3
#define PARADO 4

int transicion_t;
void initTimer4(void){
    T4CON=0;
    TMR4=0;
    PR4=39062; // 0.5 segundos
    T4CONbits.TCKPS=6; // 1:64
    IFS0bits.T4IF=0;
    IEC0bits.T4IE=1;
    IPC4bits.T4IP=4;
    IPC4bits.T4IS=2;
    T4CONbits.TON=1;
}

void setTransicion(int transicion){
    transicion_t=transicion;
}

void __attribute__ (( vector ( _TIMER_4_VECTOR ) , interrupt ( IPL4SOFT ) , nomips16 ) )
InterrupcionTimer4 ( void ){
    IFS0bits.T4IF=0; //borramos el flag
    //Aqui el código para actualizar el estado de los leds.
    switch (transicion_t) {

        case CERRADO:
            LATCCLR = (1 << 0);         // Encender RC0
            LATCSET = (1 << 1); // Apagar RC1
            break;

        case ABRIENDO:
            LATCINV = (1 << 1);         // Parpadeo RC1
            LATCSET = (1 << 0); // Apagar RC0
            break;

        case ABIERTO:
            LATCCLR = (1 << 1);         // Encender RC4
            LATCSET = (1 << 0); // Apagar RC0
            break;

        case CERRANDO:
            LATCINV = (1 << 0);         // Parpadeo RC0
            LATCSET = (1 << 1); // Apagar RC1
            break;

        case PARADO:
            LATCCLR = (1 << 0) | (1 << 1);// Encender RC0, RC1 
            break;
    }


}