
#include <xc.h>
#include "Pic32Ini.h"
#include "PWM.h"
#include "sensor.h"
#include "Timer4.h"
#include "UART1.h"

#define PIN_PULSADOR_SUBIDA 5 //RB5
#define PIN_PULSADOR_BAJADA 15 //RB15
#define FIN_CARRERA_SUBIDA 7 // RA7
#define FIN_CARRERA_BAJADA 10 //RA10
#define BOTON_SENSOR 14 // RB14

int main(void) {

    enum {
        Cerrado, Abriendo, Parado, Abierto, Cerrando
    } estado;
    estado = Parado; //inicializa el estado de la persiana a cerrado
    int estado_ant = Parado; // Para los mensajes de la UART
    int estado_act; //Para los mensajes de la UART

    int luz_ant, luz_act; //variables para detectar el cambio de luz
    int luz_t = 0; //inicializa la variable de luz a 0

    int pulsador_ant_subida, pulsador_act_subida; //variables para detectar el cambio de estado del pulsador
    int pulsador_subida = 0; //variable para detectar el pulsador de subida

    int pulsador_ant_bajada, pulsador_act_bajada; //variables para detectar el cambio de estado del pulsador
    int pulsador_bajada = 0;

    int fin_carrera_subida_ant, fin_carrera_subida_act; //variables para detectar el cambio de estado del fin de carrera
    int fin_carrera_subida = 0; //variable para detectar el fin de carrera de subida

    int fin_carrera_bajada_ant, fin_carrera_bajada_act; //variables para detectar el cambio de estado del fin de carrera
    int fin_carrera_bajada = 0; //variable para detectar el fin de carrera de bajada

    int boton_sensor_ant, boton_sensor_act;
    static int activacion_sensor = 0; //variable activar el sensor de luz

    char comando_uart[20]; // buffer para el comando UART
    int index_uart = 0; // posición actual
    int subir_UART = 0;
    int bajar_UART = 0;

    int subir = 0;
    int bajar = 0; //variables para controlar el motor
    int transicion = 0; //variable para saber la transicion de estado del motor

    ANSELA = 0;
    ANSELB = 0;
    ANSELC = 0;
    TRISA |= (1 << FIN_CARRERA_SUBIDA) | (1 << FIN_CARRERA_BAJADA);
    TRISB |= (1 << PIN_PULSADOR_SUBIDA) | (1 << PIN_PULSADOR_BAJADA) | (1 << BOTON_SENSOR); //configura el pin del pulsador como entrada
    TRISC = 0;
    LATC = 0XFF;

    INTCONbits.MVEC = 1; //habilita el modo multivector
    asm("ei"); //habilita las interrupciones

    initConversorAD(); //incializa el conversor AD
    initPWM(); //inicializa el PWM
    initTimer4(); //inicializa el Timer 4, este gestionará los LEDs
    InicializarUART1(9600);

    luz_ant = getLuz(); //obtiene el valor de la luz
    pulsador_ant_subida = (PORTB >> PIN_PULSADOR_SUBIDA)&1; //obtiene el valor del pulsador
    pulsador_ant_bajada = (PORTB >> PIN_PULSADOR_BAJADA)&1; //obtiene el valor del pulsador
    fin_carrera_subida_ant = (PORTA >> FIN_CARRERA_SUBIDA)&1; //obtiene el valor del fin de carrera
    fin_carrera_bajada_ant = (PORTA >> FIN_CARRERA_BAJADA)&1; //obtiene el valor del fin de carrera
    boton_sensor_ant = (PORTB >> BOTON_SENSOR) & 1;

    while (1) {
        luz_act = getLuz(); //obtiene el valor de la luz
        pulsador_act_subida = (PORTB >> PIN_PULSADOR_SUBIDA)&1; //obtiene el valor del pulsador
        pulsador_act_bajada = (PORTB >> PIN_PULSADOR_BAJADA)&1; //obtiene el valor del pulsador
        fin_carrera_subida_act = (PORTA >> FIN_CARRERA_SUBIDA)&1; //obtiene el valor del fin de carrera
        fin_carrera_bajada_act = (PORTA >> FIN_CARRERA_BAJADA)&1; //obtiene el valor del fin de carrera
        boton_sensor_act = (PORTB >> BOTON_SENSOR) & 1;

        char recibido = getcUART();

        if (recibido != '\0') {
            if (recibido == '\r') { // fin de comando
                comando_uart[index_uart] = '\0'; // final de cadena

                if (strcmp(comando_uart, "SUBIR") == 0) {
                    subir_UART = 1;
                    putsUART("Comando SUBIR recibido\r\n");
                } else if (strcmp(comando_uart, "BAJAR") == 0) {
                    bajar_UART = 1;
                    putsUART("Comando BAJAR recibido\r\n");
                } else {
                    putsUART("Comando desconocido\r\n");
                }

                index_uart = 0; // reiniciar buffer
            } else {
                if (index_uart < sizeof (comando_uart) - 1) {
                    comando_uart[index_uart++] = recibido;
                }
            }
        }

        if (boton_sensor_ant != boton_sensor_act && boton_sensor_act == 0) {
            activacion_sensor = !activacion_sensor;
            LATCINV = 1 << 3;
            if (activacion_sensor == 1) {
                putsUART("Sensor de luz activado\r\n");
            } else {
                putsUART("Sensor de luz desactivado\r\n");
            }
        }
        //Detecta cambios en la luz
        if (luz_ant != luz_act) {
            if (luz_act == 1) {
                luz_t = 1;
                LATCCLR = 1 << 2;
            } else {
                luz_t = 0;
                LATCSET = 1 << 2;
            }
        }
        //Detecta si se ha pulsado para subir la persiana
        if ((pulsador_ant_subida != pulsador_act_subida)&&(pulsador_act_subida == 0)) {
            pulsador_subida = 1; //si el pulsador de subida se ha pulsado, se activa la variable
        }            //Detecta si se ha pulsado para bajar la persiana
        else if ((pulsador_ant_bajada != pulsador_act_bajada)&&(pulsador_act_bajada == 0)) {
            pulsador_bajada = 1; //si el pulsador de bajada se ha pulsado, se activa la variable
        }


        if (fin_carrera_subida_act != fin_carrera_subida_ant) {
            //Detecta si se ha pulsado el fin de carrera de subida
            if (fin_carrera_subida_act == 0) { //si el fin de carrera de subida se ha activado
                fin_carrera_subida = 1; //se activa la variable de fin de carrera de subida
            }// Detecta si se ha dejado de pulsar el fin de carrera de subida
            else {
                fin_carrera_subida = 0; //si el fin de carrera de subida se ha desactivado, se desactiva la variable
            }
        }

        if (fin_carrera_bajada_act != fin_carrera_bajada_ant) {
            //Detecta si se ha pulsado el fin de carrera de bajada
            if (fin_carrera_bajada_act == 0) { //si el fin de carrera de bajada se ha activado
                fin_carrera_bajada = 1; //se activa la variable de fin de carrera de bajada
            }// Detecta si se ha dejado de pulsar el fin de carrera de bajada
            else {
                fin_carrera_bajada = 0; //si el fin de carrera de bajada se ha desactivado, se desactiva la variable
            }
        }

        switch (estado) {
            case Cerrado:
  
                if (activacion_sensor) {
                    if (luz_t || pulsador_subida||subir_UART) { 
                        estado = Abriendo;
                    }
                } else if (pulsador_subida||subir_UART) {
                    estado = Abriendo;
                }

                break;

            case Abriendo:
   
                if (pulsador_bajada||bajar_UART) {
                    estado = Parado; 
                } else if (fin_carrera_subida) { 
                    estado = Abierto; //
                }
                break;

            case Parado:
                if (pulsador_subida||subir_UART) {
                    estado = Abriendo;
                } else if (pulsador_bajada||bajar_UART) {
                    estado = Cerrando;
                }
                break;

            case Abierto:
                if (activacion_sensor) {
                    if (!luz_t || pulsador_bajada||bajar_UART) { 
                        estado = Cerrando;
                    }
                } else if (pulsador_bajada||bajar_UART) {
                    estado = Cerrando;
                }
                break;

            case Cerrando:

                if (pulsador_subida||subir_UART) {
                    estado = Parado; 
                } else if (fin_carrera_bajada) { 
                    estado = Cerrado; 
                }
                break;
        }
        estado_act = estado;
        pulsador_bajada = 0;
        pulsador_subida = 0;
        fin_carrera_bajada = 0;
        fin_carrera_subida = 0;
        subir_UART=0;
        bajar_UART=0;


        //Actualización de variables
        if (estado == Abriendo) {
            subir = 1;
            bajar = 0;
            transicion = 1;

        } else if (estado == Cerrando) {
            bajar = 1;
            subir = 0;
            transicion = 3;
        } else if (estado == Parado) {
            subir = 0;
            bajar = 0;
            transicion = 4;

        } else if (estado == Abierto) {
            subir = 0;
            bajar = 0;
            transicion = 2;
        } else if (estado == Cerrado) {
            subir = 0;
            bajar = 0;
            transicion = 0;
        }

        if (subir) {
            setDireccionMotor(1); //motor hacia arriba
            setPWM(50); //motor a 100%

        } else if (bajar) {
            setDireccionMotor(0); //motor hacia abajo
            setPWM(50); //motor a 100%
        } else {
            setPWM(0); //motor parado
        }

        if (estado_act != estado_ant) {
            estado_ant = estado_act; // Mover aquí para evitar duplicación
            switch (estado_act) {
                case Abriendo:
                    putsUART("Abriendo persiana\r\n");
                    break;
                case Cerrando:
                    putsUART("Cerrando persiana\r\n");
                    break;
                case Parado:
                    putsUART("Persiana parada\r\n");
                    break;
                case Abierto:
                    putsUART("Persiana abierta\r\n");
                    break;
                case Cerrado:
                    putsUART("Persiana cerrada\r\n");
                    break;
            }
        }


        setTransicion(transicion); //actualiza la transicion del motor
        luz_ant = luz_act;
        pulsador_ant_subida = pulsador_act_subida;
        pulsador_ant_bajada = pulsador_act_bajada;
        fin_carrera_subida_ant = fin_carrera_subida_act;
        fin_carrera_bajada_ant = fin_carrera_bajada_act;
        boton_sensor_ant = boton_sensor_act;
        estado_ant = estado_act;

    }
    return 0;
}