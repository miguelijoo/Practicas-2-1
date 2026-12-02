#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>

sem_t sempr, semc, semgen;

void *consumicion(void *arg1){
	int *vnum=(int *) arg1;
	for(int i=0;i<10;i++){
		sem_wait(&semc);
		sem_wait(&semgen); //Se regula el acceso al buffer
		printf("Consumiendo un %d de la posición %d.\n", vnum[i%5], i%5);
		vnum[i%5]=0;
		sem_post(&sempr);
		sem_post(&semgen);
	}
	pthread_exit(NULL);
}
void *produccion(void *arg2){
	int *vnum=(int *) arg2;
	for(int i=0;i<10;i++){
		sem_wait(&sempr);
		sem_wait(&semgen);
		vnum[i%5] = 1+(rand()%10);
		printf("Produciendo un %d en la posición %d.\n", vnum[i%5], i%5);
		sem_post(&semc);
		sem_post(&semgen);
	}
	pthread_exit(NULL);
}

int main(){
	srand(time(NULL));
	if(sem_init(&sempr, 0, 5)){
		fprintf(stderr, "Error al crear los semáforos.\n");
		exit(EXIT_FAILURE);
	}
	if(sem_init(&semgen, 0, 1)){
		fprintf(stderr, "Error al crear los semáforos.\n");
		exit(EXIT_FAILURE);
	}
	if(sem_init(&semc, 0, 0)){
		fprintf(stderr, "Error al crear los semáforos.\n");
		exit(EXIT_FAILURE);
	}
	pthread_t consum, prod;
	int val[5];
	if(pthread_create(&consum, NULL, (void *) consumicion, (void *) val)){
		fprintf(stderr, "Error al crear los hilos.\n");
		exit(EXIT_FAILURE);
	}
	if(pthread_create(&prod, NULL, (void *) produccion, (void *) val)){
		fprintf(stderr, "Error al crear los hilos.\n");
		exit(EXIT_FAILURE);
	}
	//Recogida de hilos
	if(pthread_join(consum,NULL)){
		fprintf(stderr, "Error al recoger el hilo.\n");
		exit(EXIT_FAILURE);
	}
	
	if(pthread_join(prod,NULL)){
		fprintf(stderr, "Error al recoger el hilo.\n");
		exit(EXIT_FAILURE);
	}
	//Destrucción de semáforos
	if(sem_destroy(&semc)){
		fprintf(stderr, "Error destruyendo los semáforos");
		exit(EXIT_FAILURE);
	}
	if(sem_destroy(&sempr)){
		fprintf(stderr, "Error destruyendo los semáforos");
		exit(EXIT_FAILURE);
	}	
	if(sem_destroy(&semgen)){
		fprintf(stderr, "Error destruyendo los semáforos");
		exit(EXIT_FAILURE);
	}
	exit(EXIT_SUCCESS);
}
