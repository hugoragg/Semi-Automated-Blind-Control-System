#include <xc.h>
#include "Pic32Ini.h"
#include "sensor.h"

int main (void){
    int luz_ant, luz_act;
    static int luz=0;
    static int subir=0;
    static int bajar=0;
    enum { Cerrado, Abriendo, Abierto, Cerrando } estado;
    estado= Cerrado;
    
    ANSELC=0;
    TRISA=0;
    TRISB=0;
    TRISC=0;
    LATA=0;
    LATB=0;
    LATC=0xFF;

    INTCONbits.MVEC=1; //habilita el modo multivector
    asm("ei"); //habilita las interrupciones

    initConversorAD(); //incializa el conversor AD

    luz_ant=getLuz(); //obtiene el valor de la luz
    while(1){
        luz_act=getLuz(); //obtiene el valor de la luz
        if (luz_ant!=luz_act){ //si la luz cambia, cambia el estado de los leds dependiendo del valor de la luz
            if (luz_act==1){
                luz=1;
            }
            else{
                luz=0;
            }
        }

        switch(estado){
            case Cerrado:
                if (luz){
                    estado=Abriendo; //cambiamos el estado a abriendo
                }
                break;

            case Abriendo:
                if (!luz){
                    estado=Cerrando; //cambiamos el estado a cerrando
                }
                break;

            case Abierto:
                if (!luz){
                    estado=Cerrando; //cambiamos el estado a cerrando
                }
                break;
            case Cerrando:
                if (luz){
                    estado=Abriendo; //cambiamos el estado a abriendo
                }
                break;
        }

        if (estado==Abriendo){
            subir=1;
            bajar=0;
        }
        else if (estado==Cerrando){
            bajar=1;
            subir=0;
        }
        else{
            subir=0;
            bajar=0;
        }



        if (subir){
            LATCCLR=1<<0;
            LATCSET=1<<1;
        }
        else if (bajar){
            LATCSET=1<<0;
            LATCCLR=1<<1;
        }

        luz_ant=luz_act;
    }

    return 0;
}