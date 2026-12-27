#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>
#include <time.h>

struct Qubit{
	double complex zero;
	double complex one;
};

void printState(struct Qubit q){

	printf("%f \n",creal(q.zero));
	printf("%f \n",creal(q.one));
}

struct Qubit xGate(struct Qubit q){
	double complex tmp = q.zero;
	q.zero = 0 * q.zero + 1* q.one;
	q.one = 1 * tmp + 0 * q.one;

	return q;
}

struct Qubit hGate(struct Qubit q){
	double complex tmp = q.zero;
	q.zero = 1 * q.zero + 1* q.one;
	q.one = 1 * tmp + (-1) * q.one;

	q.zero *= 1/sqrt(2);
	q.one *= 1/sqrt(2);

	return q;
}

struct Qubit zGate(struct Qubit q){
	double complex tmp = q.zero;
	q.zero = 1 * q.zero + 0* q.one;
	q.one = 0 * tmp + (-1) * q.one;

	return q;
}

void measureState(struct Qubit q, int amount){
	double q0 = cabs(q.zero) * cabs(q.zero);
	int zeros = 0;
	int ones = 0;
	
	for(int i = 0; i < amount; i++){
		double r = (double)rand() / RAND_MAX;
		if(r <q0) zeros++;
		else ones++;
	}

	printf("0 = %d \n", zeros);
	printf("1 = %d \n", ones);
}

int main(){

	srand(time(NULL));

	struct Qubit q0;
	struct Qubit q1;
	q0.zero = 1;
	q0.one = 0;
	q1.zero = 0;
	q1.one = 1;

	printState(q0);
	printf("\n");

	q0 = hGate(q0);

	measureState(q0, 1000);

	return 0;
}
	// double real = 1.3;
	// double imag = 4.9;
	// double complex z = CMPLX(real, imag);
	// printf("z = %.1f% + .1fi\n", creal(z), cimag(z));
