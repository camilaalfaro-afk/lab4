#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <sys/time.h>
#include <sys/syscall.h>
#include <string.h>

double V_ave = 0.0;
double g = 9.8;
double dt = 0.016;
double V_impulso = 50.0;

pthread_mutex_t mutex_V_ave;

void* HiloFisica(void* arg) {
    char buffer[128];
    for (int i = 0; i < 100; ++i) {
        pthread_mutex_lock(&mutex_V_ave);
        double temp_v = V_ave;
        usleep(50); 
        temp_v = temp_v - (g * dt);
        V_ave = temp_v;
        int len = snprintf(buffer, sizeof(buffer), "[Física] V_ave: %.2f\n", V_ave);
        syscall(SYS_write, STDOUT_FILENO, buffer, len);
        pthread_mutex_unlock(&mutex_V_ave);
        usleep(100);
    }
    return NULL;
}

void* HiloEntrada(void* arg) {
    char buffer[128];
    for (int i = 0; i < 10; ++i) {
        usleep(400); 
        pthread_mutex_lock(&mutex_V_ave);
	V_ave = V_impulso;
        int len = snprintf(buffer, sizeof(buffer), "[Entrada] Impulso aplicado! V_ave: %.2f\n", V_ave);
        syscall(SYS_write, STDOUT_FILENO, buffer, len);
        pthread_mutex_unlock(&mutex_V_ave);
    }
    return NULL;
}

int main() {
    pthread_t tid_physics, tid_input;
    struct timeval start, end;
    pthread_mutex_init(&mutex_V_ave, NULL);
    gettimeofday(&start, NULL);
    
    pthread_create(&tid_physics, NULL, HiloFisica, NULL);
    pthread_create(&tid_input, NULL, HiloEntrada, NULL);
    pthread_join(tid_physics, NULL);
    pthread_join(tid_input, NULL);
    
    gettimeofday(&end, NULL);
    double time_taken = (end.tv_sec - start.tv_sec) * 1000.0 + (end.tv_usec - start.tv_usec) / 1000.0;
    printf("\n--- Resultados (Syscall) ---\n");
    printf("Tiempo total de ejecución: %.3f ms\n", time_taken);
    pthread_mutex_destroy(&mutex_V_ave);
    return 0;
}
