#include <stdio.h>
#include <stdbool.h>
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
    int capacidad_max_vip;
    int capacidad_max_turista;
    int cant_pasajeros_a_bordo_turista;
    int cant_pasajeros_a_bordo_vip;
    double peso_actual_a_bordo;
} Ferry;
//Con esta estructura nos encargamos de gestionar el ingreso de carros a los ferrys
typedef struct {
    Vehiculo nodos[200]; // Un tamaño suficiente para un día
    int frente;
    int final;
    int cantidad;
} Cola;

//Funciones
void LeerArchivo(FILE *fp, int vec[]);//Esta fucion se encarga de leer el archivo y verificar que no este vacio, line 49
int militar_a_minutos(int hora_militar);//Se encarga de convertir una hora militar a minutos, line 105
int minutos_a_militar(int minutos_totales);//Convierte la hora natural a militar, line 108
void inicializar_ferrys(Ferry ferrys[]);
void inicializar(Cola *c);
void encolar(Cola *c,Vehiculo v);// line 125
Vehiculo desencolar(Cola *c);//line 139
bool Es_vacia(Cola *c);//Verifica si la cola esta vacia, line 155

bool puede_Embarcar(Ferry f,Vehiculo v);//Esta funcion se encargara de hacer todas las validaciones necesarias para indicar si un vehiculo puede o no acceder al ferry en cuestion

int main(){
    FILE *fp=fopen("proy1.in","r");
    int orden[3];
    Ferry ferries[3];
    inicializar_ferrys(ferries);
    if(fp==NULL){
        perror("No se ha encontrado el archivo de entrada en la raiz del programa, si deseas continuar:\n1.Copia el Archivo de entrada 'proy1.in'\n2.Abre la carpeta donde tienes el programa\n3.Pega tu archivo\n4.Ejecuta tu programa\n\nCualquier duda contacta a servicio tecnico al siguiente correo: annabellapaoli@gmail.com\n");
        return 1;
    }
  
    
    LeerArchivo(fp,orden);

    return 0;
}
void LeerArchivo(FILE *fp,int vec[]){
    // 1. Movemos el puntero al final para ver el tamaño
    fseek(fp, 0, SEEK_END);
    long tamano = ftell(fp);

    // 2. Si el tamaño es 0, informar y salir
    if (tamano == 0) {
        printf("Error: El archivo 'proy1.in' está vacío.\n");
        return; // Salimos de la función sin procesar nada
    }

    // 3. Regresar el puntero al inicio para poder leer los datos
    rewind(fp); 
    Vehiculo temp[1000];
    int codigo,j=0;
    while(!feof(fp)){
        //leer orden
        for(int i=0;i<3;i++){
            if (fscanf(fp, "%i", &vec[i]) != 1) break;
        }
        fscanf(fp,"%i",&codigo);
        temp[j].tipo=codigo/100;
        temp[j].procedencia=(codigo/10)%10;
        temp[j].lleva_pasajeros=codigo%10;
        fscanf(fp,"%i",&temp[j].num_adultos);
        fscanf(fp,"%i",&temp[j].num_tercera_edad);
        fscanf(fp,"%i",&temp[j].tipo_pasaje_adulto);
        fscanf(fp,"%i",&temp[j].tipo_pasaje_tercera);
        fscanf(fp,"%i",&temp[j].peso_kg);
        fscanf(fp,"%i",&temp[j].hora_llegada);
        fscanf(fp,"%s",&temp[j].placa);
        fscanf(fp,"%i",&temp[j].preferencia_ferry);
        j++;
    }
    printf("Se ha llenado corrrectamente");
}

int militar_a_minutos(int hora_militar){
    int horas = hora_militar / 100;    // División entera: 830 / 100 = 8
    int mins = hora_militar % 100;     // Módulo: 830 % 100 = 30
    return (horas * 60) + mins;
}

int minutos_a_militar(int minutos_totales){
    // Si la simulación pasa de medianoche (1440 mins), ajustamos
    // Aunque el enunciado dice "durante un día", es bueno prevenir.
    minutos_totales = minutos_totales % 1440; 
    
    int horas = minutos_totales / 60;
    int mins = minutos_totales % 60;
    
    return (horas * 100) + mins;
}
void inicializar(Cola *c){
    c->cantidad=0;
    c->final=0;
    c->frente=0;
    
}

void encolar(Cola *c, Vehiculo v) {
    //Verificar si hay espacio
    if (c->cantidad >= 200) { 
        printf("Error: Cola llena\n");
        return;
    }
    c->nodos[c->final] = v;
    c->final++; 
    //Si llegamos al final del arreglo, volvemos al principio (0)
    if (c->final == 200) {
        c->final = 0;
    }
    c->cantidad++;
}
Vehiculo desencolar(Cola *c) {
    //Verificar si hay algo que sacar
    Vehiculo v_vacio; // Un struct vacío por si hay error
    if (c->cantidad == 0) {
        return v_vacio; 
    }
    //Copiar el vehículo que está al frente para devolverlo
    Vehiculo v_salida = c->nodos[c->frente];
    //Mover el índice frente "virtualmente eliminamos el carro"
    c->frente++;
    if (c->frente == 200) {
        c->frente = 0;
    }
    c->cantidad--;
    return v_salida;
}
bool Es_vacia(Cola *c){
    bool Vacio=false;
    if(c->cantidad==0){
        Vacio=true;
    }
    return Vacio;
}
bool puede_Embarcar(Ferry f,Vehiculo v){
    bool Embarcar=true;
     if ( (f.cant_vehiculos_a_bordo +1) > f.capacidad_vehiculos_max ) {
         Embarcar= false; 
        }
     if ( (f.peso_actual_a_bordo + v.peso_kg) > f.capacidad_peso_max ) {
         Embarcar= false; 
        }
    int pasajeros_vip_en_carro = 0;
    int pasajeros_turista_en_carro = 0;
    // Revisar Adultos
    // 0 indica primera clase/VIP, 1 indica turista/ejecutiva
    if (v.tipo_pasaje_adulto == 0) {
        pasajeros_vip_en_carro += v.num_adultos;
    } else {
        pasajeros_turista_en_carro += v.num_adultos;
    }
    //Revisar Tercera Edad
    if (v.tipo_pasaje_tercera == 0) {
        pasajeros_vip_en_carro += v.num_tercera_edad;
    } else {
        pasajeros_turista_en_carro += v.num_tercera_edad;
    }
    //Validar si caben en la Clase Alta (VIP/Primera)
    if ( (f.cant_pasajeros_a_bordo_vip+ pasajeros_vip_en_carro) > f.capacidad_max_vip ) {
        Embarcar=false; //No caben en la zona VIP
    }

    // D. Validar si caben en la Clase Baja (Turista/Ejecutiva)
    if ( (f.cant_pasajeros_a_bordo_turista + pasajeros_turista_en_carro) > f.capacidad_max_turista) {
        Embarcar=false; //No caben en la zona Turista
    }


        return Embarcar;
}

void inicializar_ferrys(Ferry ferrys[]) {
    // FERRY 0: Lilia Concepción (Express - ID 1 en el PDF)
    strcpy(ferrys[0].nombre, "Lilia Concepcion");
    ferrys[0].tipo_ferry = 0; // 0 = Express
    ferrys[0].estado = 3;    
    ferrys[0].tiempo_viaje_ida = 35;
    
    // Capacidades Máximas
    ferrys[0].capacidad_vehiculos_max = 16;
    ferrys[0].capacidad_pasajeros_max = 50;
    ferrys[0].capacidad_peso_max = 60000.0; // 60 Toneladas -> 60,000 Kilos
    ferrys[0].capacidad_max_vip = 20;
    ferrys[0].capacidad_max_turista = 30;
    // Contadores 0
    ferrys[0].cant_vehiculos_a_bordo = 0;
    ferrys[0].cant_pasajeros_a_bordo_turista = 0;
    ferrys[0].cant_pasajeros_a_bordo_vip = 0;
    ferrys[0].peso_actual_a_bordo = 0.0;
    ferrys[0].tiempo_retorno = 0;

    //FERRY 1:La Isabela (Tradicional - ID 2 en el PDF)
    strcpy(ferrys[1].nombre, "La Isabela");
    ferrys[1].tipo_ferry = 1; // 1 = Tradicional
    ferrys[1].estado = 3;     // En Espera
    ferrys[1].tiempo_viaje_ida = 65;
    //Capacidades Máximas
    ferrys[1].capacidad_vehiculos_max = 20;
    ferrys[1].capacidad_pasajeros_max = 70;
    ferrys[1].capacidad_peso_max = 80000.0; // 80 Toneladas -> 80,000 Kilos
    ferrys[1].capacidad_max_turista = 50;
    ferrys[1].capacidad_max_vip = 20;
    //Contadores en 0
    ferrys[1].cant_vehiculos_a_bordo = 0;
    ferrys[1].cant_pasajeros_a_bordo_turista = 0;
    ferrys[1].cant_pasajeros_a_bordo_vip = 0;
    ferrys[1].peso_actual_a_bordo = 0.0;
    ferrys[1].tiempo_retorno = 0;

    //FERRY 2:La Margariteña (Tradicional - ID 3 en el PDF)

    strcpy(ferrys[2].nombre, "La Margaritena");
    ferrys[2].tipo_ferry = 1; // 1 = Tradicional
    ferrys[2].estado = 3;     // En Espera
    ferrys[2].tiempo_viaje_ida = 65;
    //Capacidades Máximas
    ferrys[2].capacidad_vehiculos_max = 18;
    ferrys[2].capacidad_pasajeros_max = 60;
    ferrys[2].capacidad_peso_max = 80000.0; // 80 Toneladas
    ferrys[2].capacidad_max_vip = 20;
    ferrys[2].capacidad_max_turista = 40;

    //Contadores en 0
    ferrys[2].cant_vehiculos_a_bordo = 0;
    ferrys[2].cant_pasajeros_a_bordo_vip = 0;
    ferrys[2].cant_pasajeros_a_bordo_turista = 0;
    ferrys[2].peso_actual_a_bordo = 0.0;
    ferrys[2].tiempo_retorno = 0;
}