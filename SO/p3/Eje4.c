#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

sem_t sempr, semc, semgen

void *consumicion(void *arg1){
	int *vnum=(int *) arg1;
	sem_wait(&semc);
	for(int i=0;i<10;i++){
		sem_wait(&semgen); //Se regula el acceso al buffer
		
		sem_post(&semgen);
	}
	sem_post(&sempr);
}
void *produccion(void *arg2){
	
}

int main(){
	if(sem_init(&sempr, 0, 5) || sem_init(&semc, 0, 0) || sem_init(&semgen(&semgen, 0, 1))){
		fprintf(stderr, "Error al crear los semáforos.\n");
		exit(EXIT_FAILURE);
	}
	pthread_t consum, prod;
	int val[5];
	if(pthread_create(&consum, NULL, (void *) consumicion, (void *) val) || pthread_create(&prod, NULL, (void *) produccion, (void *) val)){
		fprintf(stderr, "Error al crear los hilos.\n");
		exit(EXIT_FAILURE);
	}
	
}