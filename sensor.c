
#include <xc.h>
#include "sensor.h"

#define SENSOR_LUZ 0 //RA0
#define CANAL_LUZ 0 //AN0

static int luz=0; //incluido en la cabecera también


void initConversorAD(void){
    ANSELA|= 1<<CANAL_LUZ; //RA0 como entrada analógica
    TRISA|= 1<<SENSOR_LUZ; //RA0 como entrada
    AD1CON1= 0; //ADCON1=0
    AD1CON2= 3<<2; //ADCON2=3
    AD1CON3= 0X200;
    AD1CHS=0;
    AD1CON1bits.SSRC = 2;//Timer3
    AD1CON1bits.ASAM = 1;//Auto Sampling
    IFS0bits.AD1IF = 0; // Borro el flag
    IEC0bits.AD1IE = 1; // Habilito
    IPC5bits.AD1IP = 2; // Prioridad 2
    IPC5bits.AD1IS = 0; // Subprioridad 0
    AD1CON1bits.ON = 1; // Arranco el ADC
    T3CON = 0;
    TMR3 = 0;
    PR3 = 5000; // Periodo de 1 ms
    T3CON = 0x8000; // T3 ON, Div = 1
}

    __attribute__((vector(23), interrupt(IPL2SOFT), nomips16))
    void InterrupcionADC(void){
        IFS0bits.AD1IF = 0; // Se borra el flag
        int valor_medio;
        valor_medio = (ADC1BUF0+ADC1BUF1+ADC1BUF2+ADC1BUF3)>>2;
        if (valor_medio > 600){
            luz=0;
        }
        else{
            luz=1;
        }
    }

int getLuz(void){
    int luz_c;
    asm("di");
    luz_c = luz;
    asm("ei");
    return luz_c;
}



