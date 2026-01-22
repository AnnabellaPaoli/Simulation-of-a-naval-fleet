#include <stdio.h>
//Estructuras Base
typedef struct {
    char placa[10];
    int tipo;           // 1=Familiar, 2=Rustico, 5=Ambulancia, etc. (c1)
    int procedencia;    // (c2)
    int lleva_pasajeros;// (c3)
    int num_adultos;
    int num_tercera_edad;
    int tipo_pasaje_adulto; // 0=VIP, 1=Turista
    int tipo_pasaje_tercera;
    double peso_kg;     // Importante normalizar todo a Kg o Toneladas
    int hora_llegada;   // Convertir a minutos desde el inicio del día
    int preferencia_ferry; // 0=Express, 1=Tradicional
    int es_emergencia;  // 1 si es tipo 5, 6 o 7 (Prioridad)
} Vehiculo;
typedef struct {
    char nombre[30];
    int tipo_ferry;       // 0=Express, 1=Tradicional
    int estado;           // 1=Cargando, 2=Viajando, 3=En espera
    int capacidad_vehiculos_max;
    int capacidad_pasajeros_max;
    double capacidad_peso_max;
    int tiempo_viaje_ida; // 35 min o 65 min
    int tiempo_retorno;   // Contador regresivo para cuando está viajando
    
    // Lo que lleva dentro actualmente
    Vehiculo carga_actual[20]; // Array estático con la capacidad máxima posible (20 es el max del Isabela)
    int cant_vehiculos_a_bordo;
    int cant_pasajeros_a_bordo;
    double peso_actual_a_bordo;
} Ferry;
//Funciones
void LeerArchivo();//Esta fucion se encarga de leer el archivo y verificar que no este vacio
int main(){
    FILE *fp=fopen("proy1.in","r");
    if(fp==NULL){
        perror("No se ha encontrado el archivo de entrada en la raiz del programa, si deseas continuar:\n1.Copia el Archivo de entrada 'proy1.in'\n2.Abre la carpeta donde tienes el programa\n3.Pega tu archivo\n4.Ejecuta tu programa\n\nCualquier duda contacta a servicio tecnico al siguiente correo: annabellapaoli@gmail.com\n");
        return 1;
    }
    LeerArchivo(fp);

    return 0;
}