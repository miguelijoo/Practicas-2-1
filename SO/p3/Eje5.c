#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

sem_t semA, semB;

void *escribeA(void *arg1){
	for(int i=0;i<5;i++){
		sem_wait(&semA);
		printf("A");
		fflush(NULL);
		sem_post(&semB);
	}
	pthread_exit(NULL);
}

void *escribeB(void *arg2){
	for(int i=0;i<5;i++){
		sem_wait(&semB);
		printf("B");
		fflush(NULL);
		sem_post(&semA);
	}
	pthread_exit(NULL);
}

int main(){
	//Inicialización semáforos
	if(sem_init(&semA, 0, 0)){
		fprintf(stderr, "Error al iniciar el semáforo.\n");
		exit(EXIT_FAILURE);
	}
	if(sem_init(&semB, 0, 1)){
		fprintf(stderr, "Error al iniciar el semáforo.\n");
		exit(EXIT_FAILURE);
	}
	
	pthread_t th1, th2;
	//Creación de hilos
	if(pthread_create(&th1, NULL, (void *) escribeA, NULL)){
		fprintf(stderr, "Error al crear el hilo.\n");
		exit(EXIT_FAILURE);
	}
	if(pthread_create(&th2, NULL, (void *) escribeB, NULL)){
		fprintf(stderr, "Error al crear el hilo.\n");
		exit(EXIT_FAILURE);
	}
	//Recogida de hilos
	if(pthread_join(th1, NULL)){
		fprintf(stderr, "Error al recoger el hilo.\n");
		exit(EXIT_FAILURE);
	}
	if(pthread_join(th2, NULL)){
		fprintf(stderr, "Error al recoger el hilo.\n");
		exit(EXIT_FAILURE);
	}
	//Destrucción de semáforos
	if(sem_destroy(&semA)){
		fprintf(stderr, "Error al destruir el semáforo.\n");
		exit(EXIT_FAILURE);
	}
	if(sem_destroy(&semB)){
		fprintf(stderr, "Error al destruir el semáforo.\n");
		exit(EXIT_FAILURE);
	}
	printf("\n");
	exit(EXIT_SUCCESS);
}
