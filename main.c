#include <stdio.h>
#include <stdlib.h>

#include "poly_integration.c"

/**
 * ps: I'm learning English, so sorry for grammatical errors.
 * Module: main
 * 
 * Objetive:
 * - Finally test the algorithm
 *  
 */

int main(){
    IntegrationConfig* ptr_config;
    Data* ptr_data;

    double array[] = {-1, 2};
    double result = 0;
    int size = sizeof(array)/sizeof(array[0]);

    ptr_config = create_config(2, -1, 0.001);
    ptr_data = create_data(array, size);

    result = riemannIntegral(polynomial, *ptr_config, *ptr_data);

    printf("The result is: %.4lf\n", result);

    free_config(&ptr_config);
    free_data(&ptr_data);
}