#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

int par=0, impar=0;
pthread_mutex_t mtx1= PTHREAD_MUTEX_INITIALIZER, mtx2= PTHREAD_MUTEX_INITIALIZER;

void *sumapar(void *arg1){
	int vnum[5];
	int *sumaal=(int *) malloc(sizeof(int));
	if(sumaal==NULL){
		fprintf(stderr, "Error al crear la variable en el montículo.\n");
		exit(EXIT_FAILURE);
	}
	*sumaal=0;
	pthread_mutex_lock(&mtx1);
	for(int i=0;i<5;i++){
		vnum[i]=rand()%11;
		par+=vnum[i];
		*sumaal+=vnum[i];
	}
	pthread_mutex_unlock(&mtx1);
	pthread_exit((void *) sumaal);
}

void *sumaimpar(void *arg2){
	int vnum[5];
	int *sumaal=(int *) malloc(sizeof(int));
	if(sumaal==NULL){
		fprintf(stderr, "Error al crear la variable en el montículo.\n");
		exit(EXIT_FAILURE);
	}
	*sumaal=0;
	pthread_mutex_lock(&mtx2);
	for(int i=0;i<5;i++){
		vnum[i]=rand()%11;
		impar+=vnum[i];
		*sumaal+=vnum[i];
	}
	pthread_mutex_unlock(&mtx2);
	pthread_exit((void *) sumaal);
}

int main(int argc, char **argv){
	srand(time(NULL));
	if(argc!=2){
		printf("Error, ponga el programa y el número de hilos a crear.\n");
		exit(EXIT_FAILURE);
	}
	int n=atoi(argv[1]), vpos[n]; //Hago vector ya que como no sé el orden de ejecución de los hilos, mejor darle una posición única a cada hilo que una compartida ya que lo mismo el hilo hilo recibe la posición 1 que la 5 por ejecutarse tras terminar el bucle o ir en otra posición diferente.
	pthread_t vth[n];
	for(int i=0;i<n;i++){
		if((i+1)%2==0){
			vpos[i]=i+1;
			if(pthread_create(&vth[i], NULL, (void *) sumapar, (void *) &vpos[i])){
				fprintf(stderr, "Error al crear el hilo.\n");
				exit(EXIT_FAILURE);
			}
		}
		else{
			vpos[i]=i+1;
			if(pthread_create(&vth[i], NULL, (void *) sumaimpar, (void *) &vpos[i])){
				fprintf(stderr, "Error al crear el hilo.\n");
				exit(EXIT_FAILURE);
			}
		}
	}
	int *sumaparcial=NULL;
	for(int i=0;i<n;i++){
		if(pthread_join(vth[i], (void **) &sumaparcial)){
			fprintf(stderr, "Error al recoger el hilo.\n");
			exit(EXIT_FAILURE);
		}
		printf("Suma parcial del hilo %lu: %d.\n", vth[i], *sumaparcial);
		free(sumaparcial);
	}
	printf("Hilo principal:\nResultado final de la variable par: %d\nResultado final de la variable impar: %d\n", par, impar);
	exit(EXIT_SUCCESS);
}
