#include <xc.h>
#include "PWM.h"
#include "Pic32ini.h"

int main (void){
    int direccion=1;
    int duty=100;
    int incremento=-23;
    int pulsador_ant, pulsador_act;
    TRISA=0;
    TRISB|= (1<<5);
    TRISC=0;
    
    setDireccionMotor(direccion);
    initPWM();
    setPWM(duty);
    
    pulsador_ant=(PORTB>>5) & 1;
    INTCONbits.MVEC = 1;
    asm("ei");

    while(1){
        pulsador_act=(PORTB>>5) & 1;
        if ((pulsador_ant!=pulsador_act)&&(pulsador_act==0)){
            direccion=!direccion;
            duty+=incremento;
            
            if ((duty<=0)||(duty>=100)){
                incremento=-incremento;
                if (duty<=0){
                    duty=1;
                }
                else if (duty>=100){
                    duty=100;
                }
            }
            setDireccionMotor(direccion);
            setPWM(duty);
            
        }
        pulsador_ant=pulsador_act;

    }

    return 0;
}