#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>
#include <time.h>

struct Qubit{
	double complex state[4];
};

void printState(struct Qubit *q){
	printf("|00>  %f\n", creal(q->state[0]));
	printf("|01>  %f\n", creal(q->state[1]));
	printf("|10>  %f\n", creal(q->state[2]));
	printf("|11>  %f\n", creal(q->state[3]));
}

void xGate0(struct Qubit *q){
	
	double complex tmp = q->state[0];
	q->state[0] = q->state[1];
	q->state[1] = tmp;

	tmp = q->state[2];
	q->state[2] = q->state[3];
	q->state[3] = tmp;
}

void xGate1(struct Qubit *q){
	
	double complex tmp = q->state[0];
	q->state[0] = q->state[2];
	q->state[2] = tmp;

	tmp = q->state[1];
	q->state[1] = q->state[3];
	q->state[3] = tmp;
}

void hGate0(struct Qubit *q){

	double complex tmp = q->state[0];
	q->state[0] = 1 * q->state[0] + 1* q->state[1];
	q->state[1] = 1 * tmp + (-1) * q->state[1];
	q->state[0] *= 1/sqrt(2);
	q->state[1] *= 1/sqrt(2);

	tmp = q->state[2];
	q->state[2] = 1 * q->state[2] + 1* q->state[3];
	q->state[3] = 1 * tmp + (-1) * q->state[3];
	q->state[2] *= 1/sqrt(2);
	q->state[3] *= 1/sqrt(2);
}

void hGate1(struct Qubit *q){

	double complex tmp = q->state[0];
	q->state[0] = 1 * q->state[0] + 1* q->state[2];
	q->state[2] = 1 * tmp + (-1) * q->state[2];
	q->state[0] *= 1/sqrt(2);
	q->state[2] *= 1/sqrt(2);

	tmp = q->state[1];
	q->state[1] = 1 * q->state[1] + 1* q->state[3];
	q->state[3] = 1 * tmp + (-1) * q->state[3];
	q->state[1] *= 1/sqrt(2);
	q->state[3] *= 1/sqrt(2);
}

void cnot10(struct Qubit *q){
	
	double complex tmp;
	tmp = q->state[3];
	q->state[3] = q->state[2];
	q->state[2] = tmp;

}

void cnot01(struct Qubit *q){
	
	double complex tmp;
	tmp = q->state[1];
	q->state[1] = q->state[3];
	q->state[3] = tmp;

}

void measureState(struct Qubit *q, int amount){
	
	double p[4];
	
	for(int i = 0; i < 4; i++){
		p[i] = cabs(q->state[i]) * cabs(q->state[i]);
	}
	int zerozero = 0;
	int zeroone = 0;
	int onezero = 0;
	int oneone = 0;

	for(int i = 0; i < amount; i++){
		double r = (double)rand() / RAND_MAX;
		if(r < p[0]) zerozero++;
		else if(r < p[0] + p[1]) zeroone++;
		else if(r < p[0] + p[1] + p[2]) onezero++;
		else oneone++;
	}
		printf("00 = %d \n", zerozero);
		printf("01 = %d \n", zeroone);
		printf("10 = %d \n", onezero);
		printf("11 = %d \n", oneone);
}

void applyGate(struct Qubit *q, int k, double complex m[2][2]){
	
	int dist = 1;
	for(int i = 0; i < k; i++){
		dist *= 2;
	}

	for(int i = 0; i < 4; i++){
		// only start a pair where qubit k is 0
		if((i / dist) % 2 == 0){
			double complex a = q->state[i];
			double complex b = q->state[i + dist];

			q->state[i]        = m[0][0] * a + m[0][1] * b;
			q->state[i + dist] = m[1][0] * a + m[1][1] * b;
		}
	}
}

int main(){

	double complex X[2][2] = {{0, 1},
                          {1, 0}};
	double complex H[2][2] = {{1/sqrt(2),  1/sqrt(2)},
                          {1/sqrt(2), -1/sqrt(2)}};
	
	srand(time(NULL));	

	struct Qubit q;
	q.state[0] = 1;
	q.state[1] = 0;
	q.state[2] = 0;
	q.state[3] = 0;

	printState(&q);
	printf("\n");

	applyGate(&q, 1, H);

	printf("\n");
	printState(&q);

	return 0;
}
