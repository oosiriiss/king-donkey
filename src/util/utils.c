//
// Created by oosir on 31.12.2023.
//
#include "utils.h"
#include <stdlib.h>
#include <math.h>
#include "memory.h"
double roundDecimalPlaces(double x, int decimalPlaces) {
    int multiplier = pow(10,decimalPlaces);
    return round(x * multiplier) / multiplier;
}

void memswap(const void* a,const void* b,int elSize){

	char * p_a = (char*) a;
	char * p_b = (char*) b;

	for(int i = 0; i < elSize;i++) {

		char temp = *p_b;

		*p_b = *p_a;
		*p_a = temp;

		p_a++,p_b++;
	}
}