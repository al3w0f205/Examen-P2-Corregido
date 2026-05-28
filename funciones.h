#include <stdio.h>
#include <string.h>

#define MAX_SENSORES 20
#define MAX_LECTURAS 5

typedef struct {
    char id[6];
    char tipo;
    int numLecturas;
    int lecturas[MAX_LECTURAS];
} Sensor;

void leerCadena(char *cadena, int n);
int validarIntRango(int a, int b);
int menu(void);
void configurarUmbrales(int *tempMax, int *humMax);
void crearSensor(Sensor lista[], int *cont);
void registrarMedicion(Sensor lista[], int cont);
void mostrarReporte(Sensor lista[], int cont, int tempMax, int humMax);