#include <xc.h>
#include "Pic32Ini.h"
#include "PWM.h"
#include "sensor.h"
#include "Timer4.h"

#define FIN_CARRERA_SUBIDA 14 //RB14
#define FIN_CARRERA_BAJADA 7 // RA7

int main (void){
    enum { Cerrado, Abriendo, Parado, Abierto, Cerrando } estado;
    int luz_ant, luz_act; //variables para detectar el cambio de luz
    int luz_t;
    int subir=0;
    int bajar=0; //variables para controlar el motor
    int transcion=0;
    estado=Abriendo; //inicializa el estado de la persiana a cerrado
    luz_t=0; //inicializa la variable de luz a 0
    
    TRISA=0;
    TRISB=0;
    TRISC=0;

    INTCONbits.MVEC=1; //habilita el modo multivector
    asm("ei"); //habilita las interrupciones

    initConversorAD(); //incializa el conversor AD
    initPWM(); //inicializa el PWM
    initTimer4(); //inicializa el Timer 4, este gestionará los LEDs

    luz_ant=getLuz(); //obtiene el valor de la luz
    while(1){
        luz_act=getLuz(); //obtiene el valor de la luz
        if (luz_ant!=luz_act){
            if (luz_act==1){
                luz_t=1;
            }

            else{
                luz_t=0;
            }
        }

        switch(estado){
            case Cerrado:
                if (luz_t){
                    estado=Abriendo; //cambiamos el estado a abriendo
                }
                break;

            case Abriendo:
                if (!luz_t){
                    estado=Cerrando; //cambiamos el estado a cerrando
                }
                break;
            
            case Parado:
                if (luz_t){
                    estado=Abriendo; //cambiamos el estado a abriendo
                }
                else{
                    estado=Cerrado; //cambiamos el estado a cerrado
                }
                break;
            case Abierto:
                if (!luz_t){
                    estado=Cerrando; //cambiamos el estado a cerrando
                }
                break;
            case Cerrando:
                if (luz_t){
                    estado=Abriendo; //cambiamos el estado a abriendo
                }
                break;
        }

        if (estado==Abriendo){
            subir=1;
            bajar=0;
            transcion=1;
        }
        else if (estado==Cerrando){
            bajar=1;
            subir=0;
            transcion=3;
        }
        else if(estado==Cerrado){
            subir=0;
            bajar=0;
            transcion=0;
        }
        else if(estado==Abierto){
            subir=0;
            bajar=0;
            transcion=2;
        }
        else if(estado==Parado){
            subir=0;
            bajar=0;
            transcion=4;
        }

        if (subir){
            setDireccionMotor(1); //motor hacia arriba
            setPWM(75); //motor a 100%
        }
        else if(bajar){
            setDireccionMotor(0); //motor hacia abajo
            setPWM(75); //motor a 100%
        }
        else{
            setPWM(0); //motor parado
        }

        luz_ant=luz_act; //actualiza el valor de la luz anterior
        setTransicion(transcion); //actualiza el estado de los LEDs
    }
    return 0;
}