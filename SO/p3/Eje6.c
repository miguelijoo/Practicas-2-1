#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

struct semaforos{ //Esto vale? O es trampa?
	sem_t *semA, *semB;
};

void *escribeA(void *arg1){
	struct semaforos *semAB1 = (struct semaforos *) arg1;
	for(int i=0;i<5;i++){
		sem_wait(semAB1->semA);
		printf("A");
		fflush(NULL);
		sem_post(semAB1->semB);
	}
	pthread_exit(NULL);
}

void *escribeB(void *arg2){
	struct semaforos *semAB2 = (struct semaforos *) arg2;
	for(int i=0;i<5;i++){
		sem_wait(semAB2->semB);
		printf("B");
		fflush(NULL);
		sem_post(semAB2->semA);
	}
	pthread_exit(NULL);
}

int main(){
	sem_t semAog, semBog;
	struct semaforos semAB;
	semAB.semA=&semAog;
	semAB.semB=&semBog;
	//Inicialización de semáforos
	if(sem_init(semAB.semA, 0, 0)){
		fprintf(stderr, "Error al iniciar el semáforo.\n");
		exit(EXIT_FAILURE);
	}
	if(sem_init(semAB.semB, 0, 1)){
		fprintf(stderr, "Error al iniciar el semáforo.\n");
		exit(EXIT_FAILURE);
	}
	//Creación de hilos
	pthread_t th1, th2;
	if(pthread_create(&th1, NULL, (void *) escribeA,(void *) &semAB)){
		fprintf(stderr, "Error al crear el hilo.\n");
		exit(EXIT_FAILURE);
	}
	if(pthread_create(&th2, NULL, (void *) escribeB, (void *) &semAB)){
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
	if(sem_destroy(semAB.semA)){
		fprintf(stderr, "Error al destruir el semáforo.\n");
		exit(EXIT_FAILURE);
	}
	if(sem_destroy(semAB.semB)){
		fprintf(stderr, "Error al destruir el semáforo.\n");
		exit(EXIT_FAILURE);
	}
	printf("\n");
	exit(EXIT_SUCCESS);
}
