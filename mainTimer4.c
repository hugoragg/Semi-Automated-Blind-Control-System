#include <xc.h>
#include "Timer4.h"
#include "Pic32Ini.h"

#define PIN_PULSADOR 5

int main(void){
    int pulsador_ant, pulsador_act;
    static int estado=0;
    TRISA=0;
    TRISB|= (1<<PIN_PULSADOR);
    TRISC=0;
    LATA=0;
    LATB=0;
    LATC=0xFF;
    
    INTCONbits.MVEC=1;
    asm("ei");

    initTimer4();

    pulsador_ant=(PORTB>>PIN_PULSADOR)&1;
    while(1){
        pulsador_act=(PORTB>>PIN_PULSADOR)&1;
        if ((pulsador_ant!=pulsador_act)&&(pulsador_act==0)){
            estado++;
            if (estado>=4){
                estado=0;
            }

        }
        setEstado(estado);
        pulsador_ant=pulsador_act;

    }
    return 0;
}