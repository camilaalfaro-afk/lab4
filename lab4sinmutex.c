#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <sys/time.h>

double V_ave = 0.0;
double g = 9.8;
double dt = 0.016;
double V_impulso = 50.0;

void* HiloFisica(void* arg) {
    for (int i = 0; i < 100; ++i) {
        double temp_v = V_ave;   
        usleep(50);              
        temp_v = temp_v - (g * dt);
        V_ave = temp_v; 
        printf("Velocidad calculada: %.2f\n", V_ave);
        usleep(100);
    }
    return NULL;
}

void* HiloEntrada(void* arg) {
    for (int i = 0; i < 10; ++i) {
        usleep(400); 
        V_ave = V_impulso;       
        printf("Impulso aplicado | V_ave: %.2f\n", V_ave);
    }
    return NULL;
}

int main() {
    pthread_t tid_physics, tid_input;
    struct timeval start, end;

    gettimeofday(&start, NULL);
    
    pthread_create(&tid_physics, NULL, HiloFisica, NULL);
    pthread_create(&tid_input, NULL, HiloEntrada, NULL);
    
    pthread_join(tid_physics, NULL);
    pthread_join(tid_input, NULL);
    
    gettimeofday(&end, NULL);
    double time_taken = (end.tv_sec - start.tv_sec) * 1000.0 + (end.tv_usec - start.tv_usec) / 1000.0;
    
    printf("\n--- Resultados Escenario 5.1 ---\n");
    printf("Tiempo total: %.3f ms\n", time_taken);
    
    return 0;
}
