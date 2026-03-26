
#include "PWM.h"
#include <xc.h>

void initPWM (void){
    TRISC &= ~((1<<7)|(1<<6)); //RC7 Y RC6 como salidas
    SYSKEY=0xAA996655;
    SYSKEY=0x556699AA;
    RPC7R=5; //RPC7 como OC1
    SYSKEY=0x1CA11CA1;
    OC1CON = 0; // OC OFF
    OC1R = 0; // Tiempo en alto de 2 ms inicial
    OC1RS = 0;
    OC1CON = 0x8006; // OC ON, modo PWM sin faltas
    T2CON = 0;
    TMR2 = 0;
    PR2 = 49999; // Periodo de 20 ms
    T2CON = 0x8010; // T2 ON, Div = 2
}

void setPWM(int duty){
    if (duty >=100){
        OC1RS = 49999;
    }
    else if (duty <= 0){
        OC1RS = 0;
    }
    else{
        OC1RS = (duty*49999)/100;
    }
}

void stopPWM(void){
    OC1CONbits.ON = 0;
    T2CONbits.ON = 0;
}

void setDireccionMotor(int dir){
    if (dir==0){
        LATCCLR=1<<6; //pin de direccion del motor RC6
    }
    else if (dir==1){
        LATCSET=1<<6;
    }
    else{

    }
}


