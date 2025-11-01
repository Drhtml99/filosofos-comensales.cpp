//Nombre del programa: Algoritmo filosofos comensales - problema de concurrencia
//Autor: Juan Manuel Urrego
//Fecha: 29/10/25
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <time.h>

#define N 3 // ¡3 controladores
#define TIEMPO 5 

pthread_t hilos[N];
sem_t zonas[N]; // 3 zonas compartidas
int ejecutar = 1;

// Colores
#define AZUL "\x1b[34m"
#define AMARILLO "\x1b[33m"
#define VERDE "\x1b[32m"
#define ROJO "\x1b[31m"
#define RESET "\x1b[0m"

// Imprimir con tiempo
void print(const char *color, const char *msg, int id) {
 struct timespec ts;
 clock_gettime(CLOCK_REALTIME, &ts);
 printf("%s[%.3f] Ctrl %d: %s%s\n", color, ts.tv_sec + ts.tv_nsec/1e9, id, msg, RESET);
 fflush(stdout);
}

void *controlador(void *arg) {
 int id = *(int*)arg;
 int izq = id;
 int der = (id + 1) % N;
 char buf[100];

 while (ejecutar) {
 // 1. Monitorear
 sprintf(buf, "monitoreando...");
 print(AZUL, buf, id);
 usleep(300000 + rand() % 500000); // 0.3 - 0.8s

 // 2. Intentar adquirir
 sprintf(buf, "quiere zonas %d y %d", izq, der);
 print(AMARILLO, buf, id);

 if (id == N-1) { // Último: orden inverso
      sem_wait(&zonas[der]);
      print(VERDE, "tomó derecha", id);
      usleep(100000);
      sem_wait(&zonas[izq]);
print(VERDE, "tomó izquierda", id);
} else {
sem_wait(&zonas[izq]);
 print(VERDE, "tomó izquierda", id);
 usleep(100000);
 sem_wait(&zonas[der]);
 print(VERDE, "tomó derecha", id);
}
 
 // 3. Ajustar
 sprintf(buf, "ajustando %d y %d", izq, der);
 print(ROJO, buf, id);
 usleep(1000000 + rand() % 1000000); // 1 - 2s

 // 4. Liberar
 sem_post(&zonas[izq]);
 sem_post(&zonas[der]);
 sprintf(buf, "liberó %d y %d", izq, der);
 print(VERDE, buf, id);
 }
 return NULL;
}

int main() {
 srand(42); // ¡Salida siempre igual!
 int ids[N];

 printf(AMARILLO "=== SIGET: 3 Controladores ===\n" RESET);
 printf("Zonas: 0-1-2 | Duración: %ds\n\n", TIEMPO);

 // Inicializar
for (int i = 0; i < N; i++) {
sem_init(&zonas[i], 0, 1);
ids[i] = i;
}

 // Crear 3 hilos
 for (int i = 0; i < N; i++) {
pthread_create(&hilos[i], NULL, controlador, &ids[i]);
}

 sleep(TIEMPO);
 ejecutar = 0;
 // Esperar
 for (int i = 0; i < N; i++) {
 pthread_join(hilos[i], NULL);
 sem_destroy(&zonas[i]);
}

 printf(AMARILLO "\n=== Fin ===\n" RESET);
 return 0;
}