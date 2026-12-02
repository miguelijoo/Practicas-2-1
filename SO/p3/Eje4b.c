#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>

#define PRODUCTORES 3
#define CONSUMIDORES 3

sem_t semc, sempr, semgen;
int nc=0, np=0;

void *consume(void *arg1){
	int *v = (int *) arg1;
	sem_wait(&semc);
	sem_wait(&semgen);
	printf("Consumiendo un %d de la posición %d.\n", v[nc], nc);
	v[nc]=0;
	nc++;
	sem_post(&semgen);
	sem_post(&sempr);
	pthread_exit(NULL);
}

void *produce(void *arg2){
	int *v= (int *) arg2;
	sem_wait(&sempr);
	sem_wait(&semgen);
	v[np]=1+(rand()%10);
	printf("Produciendo un %d en la posición %d.\n", v[np], np);
	np++;
	sem_post(&semgen);
	sem_post(&semc);
	pthread_exit(NULL);
}

int main(){
	srand(time(NULL));
	pthread_t vthc[3], vthp[3];
	int num[3];
	if(sem_init(&semgen, 0, 1)){
		fprintf(stderr, "Error al crear el semáforo.\n");
		exit(EXIT_FAILURE);
	}
	if(sem_init(&semc, 0, 0)){
		fprintf(stderr, "Error al crear el semáforo.\n");
		exit(EXIT_FAILURE);
	}
	if(sem_init(&sempr,0, 3)){
		fprintf(stderr, "Error al crear el semáforo.\n");
		exit(EXIT_FAILURE);
	}
	for(int i=0;i<3;i++){
		if(pthread_create(&vthc[i], NULL, (void *) consume, (void *) num)){
			fprintf(stderr, "Error al crear los hilos.\n");
			exit(EXIT_FAILURE);
		}
		if(pthread_create(&vthp[i], NULL, (void *) produce, (void *) num)){
			fprintf(stderr, "Error al crear los hilos.\n");
			exit(EXIT_FAILURE);
		}
	}
	for(int i=0;i<3;i++){
		if(pthread_join(vthc[i], NULL)){
			fprintf(stderr, "Error al recoger los hilos.\n");
			exit(EXIT_FAILURE);
		}
		if(pthread_join(vthp[i], NULL)){
			fprintf(stderr, "Error al recoger los hilos.\n");
			exit(EXIT_FAILURE);
		}
	}
	if(sem_destroy(&semgen)){
		fprintf(stderr, "Error al destruir los semáforos.\n");
		exit(EXIT_FAILURE);
	}
	if(sem_destroy(&semc)){
		fprintf(stderr, "Error al destruir los semáforos.\n");
		exit(EXIT_FAILURE);
	}
	if(sem_destroy(&sempr)){
		fprintf(stderr, "Error al destruir los semáforos.\n");
		exit(EXIT_FAILURE);
	}
}
