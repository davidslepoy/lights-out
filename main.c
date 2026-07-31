#include <stdio.h>
#include <windows.h> //Libreria utilizada para hacer el sleep cuando termine la partida

#define cantidad_configuraciones 3
// Colores ANSI para la interfaz de consola
#define YELLOW "\033[43;30m"  // Fondo amarillo, texto negro
#define BLACK  "\033[40;37m"  // Fondo Negro, texto gris
#define RESET  "\033[0m"      // Reset de colores

int MenuDimension();
//En esta funcion vamos a mostrar el menu y darle para elegir al usuario la dimension o si quiere terminar.

void cargarConfiguracionInicial(int, int[][*], int[], int[], int[]);
//En esta funcion vamos a elegir entre las configuraciones iniciales. Se le pasa la dimension, la matriz,
//y se le pasan los arreglos de cada una de las dimensiones para que sepa cuales de las configuraciones ya fueron usadas.

void mostrarMatriz(int, int[][*]);
// Muestra la matriz por consola, se le pasara la dimension y la matriz para esa dimension

void alternarCelda(int, int[][*], int, int);
// Modifica la accion de la celda, se le pasara dimension, matriz, fila y columna

void jugarCelda(int , int [][*], int, int);
// Hace la jugada el jugador y alterna la celda y muestra la matriz final. Se le pasara dimension, matriz, fila y columna

int verificarVictoria(int, int[][*]);
// Muestra si efectivamente gano el participante, es decir muestra si todas las celdas estan apagadas. Se le pasara la dimension y la matriz

void mostrarEstadisticas(int[3][5]);
// Mustra la estadistica al final del juego. Se le pasara la dimension



int main(){
    //Programa principal, aca se ejecutan las funciones y el programa.

    //victoria es una variable que en caso de ganar es 1, sino es 0.
    //limite es el limite de movimientos que depende de la dimension
    int dimension ,fila, columna, victoria, contador_jugadas, limite;
    int dim3[3] = {0}, dim4[3] = {0}, dim5[3] = {0}; //Arreglo el cual contiene los valores de las matrices iniciales.
    int estadisticas[3][5] = {0}; //Matriz en el cual se van a guardas las estadisticas por dimension: ganadas, perdidas, jugadas, interacciones, abandonadas 
    do{
        dimension = MenuDimension();
        contador_jugadas = 0;
        limite = dimension * 5;

        if (dimension == 0) {
            printf("Saliendo del juego...\n");
            mostrarEstadisticas(estadisticas);
            return 0;
        }

        //Agrego las partidas jugadas en la fila dimension -3, columna 2(en caso de que la dimension es 3 se agraga en la fila 0)
        estadisticas[dimension - 3][2] ++; 

        printf("\nElegiste jugar en dimension %dx%d\n", dimension, dimension);
        int matriz[dimension][dimension];

        cargarConfiguracionInicial(dimension, matriz, dim3, dim4, dim5);

        do{
            mostrarMatriz(dimension, matriz);

                printf("En caso de que quiera abandonar ingrese -1 por taclado en el lugar de filas o columnas\n");
                printf("Ingrese fila entre 0 y %d: ", dimension -1);
                
                //Agregamos una validacion en caso de que haya seleccionado un elemento no entero.
                while(scanf("%d", &fila) != 1 ||(fila<0 || fila>= dimension)){
                    if (fila == -1){
                        break;
                    }
                    printf("\nIngrese solo numeros enteros. Ingrese fila entre 0 y %d: ", dimension -1);
                    while (getchar() != '\n'); 
                };
                
                //Si ingresa -1 abandona la partida.
                if (fila == -1){
                    printf("Abandonando partida... \n");
                    estadisticas[dimension - 3][4] ++;
                    break;
                }

                printf("Ingrese columna entre 0 y %d: ", dimension -1);
                while(scanf("%d", &columna) != 1 || (columna<0 || columna >= dimension)){
                    if (columna == -1){
                    break;
                }
                    printf("\nIngrese solo numeros enteros. Ingrese columna entre 0 y %d: ", dimension -1);
                    while (getchar() != '\n'); 
                };

                if (columna == -1){
                    printf("Abandonando partida... \n");
                    estadisticas[dimension - 3][4] ++;
                    break;
                }

            contador_jugadas ++;

            jugarCelda(dimension, matriz, fila, columna);
            
            estadisticas[dimension - 3][3] ++; //Contador de interacciones, guardo en la fila dimension -3, columna 3

            victoria = verificarVictoria(dimension, matriz);

            printf("Movimiento fila: %d, columna: %d \n", fila, columna);

            if (victoria != 0){
                printf("Todavia no ganaste, hace otro movimiento \n");
                printf("\nTe quedan %d/%d movimientos disponibles\n", contador_jugadas, limite);
            }

        }while(victoria == 1 && contador_jugadas < limite && (fila != -1 || columna != -1)); //Condicion, en caso de que gane o llegue al limite de movimientos sale
        
        if(victoria == 0 && (fila != -1 && columna != -1)){
                mostrarMatriz(dimension, matriz);//Matriz final.
                printf("\nFelicitaciones ganaste! :) \n");
                //Agrego la cantidad de partidas ganadas a la matriz, el elemento en la fila dimension -3, columna 0 es las ganadas
                estadisticas[dimension - 3][0] ++;
                }
        else if (contador_jugadas == limite){
                mostrarMatriz(dimension, matriz);//Matriz final.
                printf("Partida finalizada, perdiste :(\n");
                //Agrego la cantidad de partidas perdidas a la matriz, el elemento en la fila dimension -3 y columna 1
                estadisticas[dimension - 3][1] ++;
                }
        Sleep(4000); //Agregue el sleep para que tarde un poco en volver a mostrar el menu
    }while(dimension != 0); // salio del menu inicial
    return 0;
}

int MenuDimension() {
    int opcion;
    //Menu inicial, retorna la dimension de la matriz o 0 si decide salir.
        printf("\n===== APAGA LAS LUCES =====\n");
        printf("1. Jugar 3x3\n");
        printf("2. Jugar 4x4\n");
        printf("3. Jugar 5x5\n");
        printf("0. Salir\n");
        printf("Ingrese una opcion: ");
        while(scanf("%d", &opcion) != 1 || (opcion < 0 || opcion > 3)){
                printf("Opcion invalida. Intente nuevamente.\n");
                printf("Ingrese una opcion entre 0 y 3: ");
                while (getchar() != '\n'); 
                }

        switch (opcion) {
            case 1:
                return 3;

            case 2:
                return 4;

            case 3:
                return 5;

            case 0:
                return 0;

            default:
                printf("Opcion invalida. Intente nuevamente.\n");
        }

    return 0;
}

void cargarConfiguracionInicial(int dimension, int matriz[dimension][dimension], int usadas3[cantidad_configuraciones], int usadas4[cantidad_configuraciones], int usadas5[cantidad_configuraciones])
{//Esta funcion carga la configuracion inicial, dependiendo de la dimension y el estado de las matrices ya usadas recibidas en los parametros
 // recibidos como parametros usadas[](arreglo con 3 valores los cuales seran 1s o 0s en caso de que ya hayan sido usadas o no)
    int i, j;

    //Inicializo la matriz con ceros para no tener problemas en el futuro.
    for (i = 0; i < dimension; i++) {
        for (j = 0; j < dimension; j++) {
            matriz[i][j] = 0;
        }
    }

    //Configuraciones iniciales para cada dimension.
    if (dimension == 3){
        //En caso de que que todas sean 0 o 1 en el arreglo, entraria en este condicional
        if ((usadas3[0]==1 && usadas3[1] == 1 && usadas3[2] == 1)||(usadas3[0]== 0 && usadas3[1] == 0 && usadas3[2] == 0)){
            //configuracion A 3x3
            matriz[0][0] = 1;
            matriz[0][2] = 1;
            matriz[1][1] = 1;
            matriz[2][0] = 1;
            matriz[2][2] = 1;

            //En caso de que sean todos 1, reiniciaria el arreglo, si no suma uno a esta configuracion inicial
            if (usadas3[0]==1){
                for (i=0; i<cantidad_configuraciones; i++){
                    usadas3[i]=0;
                }
            }
            else{
                usadas3[0] ++;
            }
        }


        else if(usadas3[0]==1 && usadas3[1] == 0){
            //configuracion B 3x3
            matriz[0][1] = 1;
            matriz[1][0] = 1; 
            matriz[1][1] = 1; 
            matriz[1][2] = 1;                  
            matriz[2][1] = 1;

            usadas3[1] ++;
        }
        else{
            //configuracion C 3x3
            matriz[0][0] = 1; 
            matriz[0][1] = 1;                  
            matriz[1][1] = 1; 
            matriz[1][2] = 1;
            matriz[2][0] = 1;

            usadas3[2] ++;
        }
    }
    else if(dimension == 4){
        if ((usadas4[0]==1 && usadas4[1] == 1 && usadas4[2] == 1)||(usadas4[0]== 0 && usadas4[1] == 0 && usadas4[2] == 0)){
            //configuracion A 4x4
            matriz[0][0] = 1;
            matriz[0][2] = 1;
            matriz[1][1] = 1;
            matriz[1][3] = 1;
            matriz[2][0] = 1;
            matriz[2][2] = 1;
            matriz[3][1] = 1;
            matriz[3][3] = 1;

            if (usadas4[0]==1){
                for (i=0; i<cantidad_configuraciones; i++){
                    usadas4[i]=0;
                }
            }
            else{
                usadas4[0] ++;
            }
        }
        else if(usadas4[0]==1 && usadas4[1] == 0){
            //configuracion B 4x4
            matriz[0][1] = 1;
            matriz[0][2] = 1;
            matriz[1][0] = 1;
            matriz[1][3] = 1;
            matriz[2][0] = 1;
            matriz[2][3] = 1;
            matriz[3][1] = 1;   
            matriz[3][2] = 1;
            
            usadas4[1] ++;
        }
        else{
            //configuracion C 4x4
            matriz[0][0] = 1;   
            matriz[0][1] = 1; 
            matriz[0][2] = 1;
            matriz[1][1] = 1;
            matriz[1][3] = 1;
            matriz[2][0] = 1;
            matriz[2][2] = 1;
            matriz[3][2] = 1;
            matriz[3][3] = 1;
           
            
            usadas4[2] ++;
        }
    }
    else{
        if ((usadas5[0]==1 && usadas5[1] == 1 && usadas5[2] == 1)||(usadas5[0]== 0 && usadas5[1] == 0 && usadas5[2] == 0)){
            //configuracion A 5x5
            matriz[0][0] = 1;
            matriz[0][2] = 1;
            matriz[0][4] = 1;
            matriz[1][1] = 1;
            matriz[1][3] = 1;
            matriz[2][0] = 1;
            matriz[2][2] = 1;
            matriz[2][4] = 1;
            matriz[3][1] = 1;
            matriz[3][3] = 1;
            matriz[4][0] = 1;
            matriz[4][2] = 1;
            matriz[4][4] = 1;

            if (usadas5[0]==1){
                for (i=0; i<cantidad_configuraciones; i++){
                    usadas5[i]=0;
                }
            }
            else{
                usadas5[0] ++;
            }
        }
        else if(usadas5[0]==1 && usadas5[1] == 0){
            //configuracion B 5x5
            matriz[0][2] = 1;
            matriz[1][1] = 1;
            matriz[1][2] = 1;
            matriz[1][3] = 1;
            matriz[2][0] = 1;
            matriz[2][1] = 1;
            matriz[2][2] = 1;
            matriz[2][3] = 1;
            matriz[2][4] = 1;
            matriz[3][1] = 1;
            matriz[3][2] = 1;
            matriz[3][3] = 1;
            matriz[4][2] = 1;

            usadas5[1] ++;
        }
        else{
            //configuracion C 5x5
            matriz[0][0] = 1;
            matriz[0][1] = 1;
            matriz[0][4] = 1;
            matriz[1][1] = 1;
            matriz[1][2] = 1;
            matriz[2][0] = 1;
            matriz[2][2] = 1;
            matriz[2][4] = 1;
            matriz[3][2] = 1;
            matriz[3][3] = 1;
            matriz[4][0] = 1;
            matriz[4][3] = 1;
            matriz[4][4] = 1;

            usadas5[2] ++ ;
        }
    }
}

void mostrarMatriz(int dimension, int matriz[dimension][dimension]){
    //Esta funcion es la encargada de mostrar la matriz por pantalla.
    int i, j;

    printf("\nEstado actual de la matriz:\n\n");
    
    // Margen inicial y columnas de la matriz.
    printf("   ");
    for (j = 0; j < dimension; j++) {
        printf("%d    ", j);
    }

    printf("\n");

    for (i = 0; i < dimension; i++) {
        //Numero de fila y color amarillo en caso de que su valor sea 1, negro en caso contrario.
        printf("%d ", i);

        for (j = 0; j < dimension; j++) {
            if (matriz[i][j] == 1) {
                printf("|%s   %s", YELLOW, RESET);
            } else {
                printf("|%s   %s", BLACK, RESET);
            }
        }

        printf("\n");
    }

    printf("\n");
}

void alternarCelda(int dimension, int matriz[dimension][dimension], int fila, int columna){
    //Esta funcion alterna el valor actual de la fila y columna que se pase como parametro, tranforma en 0 el 1 o el 1 en 0.
    if ((fila >= 0 && fila < dimension && columna >= 0 && columna < dimension )){
        if (matriz[fila][columna] == 1){
            matriz[fila][columna] = 0;
        }
        else{
            matriz[fila][columna] = 1;
        }
    }
}
void jugarCelda(int dimension, int matriz[dimension][dimension], int fila, int columna){
    //Esta funcion pasa modifica los 5 valores, la celda seleccionada y sus 4 vecinos, 2 verticales y 2 horizontales.
    alternarCelda(dimension, matriz, fila, columna);
    alternarCelda(dimension, matriz, fila-1, columna);
    alternarCelda(dimension, matriz, fila+1, columna);
    alternarCelda(dimension, matriz, fila, columna-1);
    alternarCelda(dimension, matriz, fila, columna+1);
}

int verificarVictoria(int dimension, int matriz[dimension][dimension]){
    // Esta funcion verifica si efectivamente gano la partida, todos los valores deberian ser 0. Por lo tanto al tener un 1, este se descarta.
    int i, j;

    for(i=0; i<dimension; i++){
        for (j=0; j<dimension; j++){
            if(matriz[i][j] == 1){
                return 1;
            }
        }
    }
    return 0;
}

void mostrarEstadisticas(int est[3][5]){
    //Esta funcion muesta las estadisticas finales. Se guardan estos en una matriz fija de 3x5 donde cada fila es una dimension de las opciones
    // Mientras que las columnas representan Ganadas, Perdidas, Jugadas, Interacciones totales y Abandonadas. Si se abandono en alguna se muestra.
    if (est[0][4]==0){
    printf("Partidas en 3x3 - #Ganadas %d vs #Perdidas %d - #Jugadas %d - #Interacciones total %d\n", est[0][0], est[0][1], est[0][2], est[0][3]);
    }
    else{
        printf("Partidas en 3x3 - #Ganadas %d vs #Perdidas %d - #Jugadas %d - #Interacciones total %d - #Abandonadas %d\n", est[0][0], est[0][1], est[0][2], est[0][3], est[0][4]);
    }

    if (est[1][4]==0){
    printf("Partidas en 4x4 - #Ganadas %d vs #Perdidas %d - #Jugadas %d - #Interacciones total %d\n", est[1][0], est[1][1], est[1][2], est[1][3]);
    }
    else{
        printf("Partidas en 4x4 - #Ganadas %d vs #Perdidas %d - #Jugadas %d - #Interacciones total %d - #Abandonadas %d\n", est[1][0], est[1][1], est[1][2], est[1][3], est[1][4]);
    }

    if (est[2][4]==0){
    printf("Partidas en 5x5 - #Ganadas %d vs #Perdidas %d - #Jugadas %d - #Interacciones total %d\n", est[2][0], est[2][1], est[2][2], est[2][3]);
    }
    else{
        printf("Partidas en 5x5 - #Ganadas %d vs #Perdidas %d - #Jugadas %d - #Interacciones total %d - #Abandonadas %d\n", est[2][0], est[2][1], est[2][2], est[2][3], est[2][4]);
    }
}