#ifndef POLY_INTEGRATION_C
#define POLY_INTEGRATION_C

#include <stdio.h>
#include <stdlib.h>

#include "poly_integration.h"

/**
 * ps: I'm learning English, so sorry for grammatical errors.
 * Module: Implementation 
 * 
 * Objetive:
 * - Implement numerical integration algorithms.
 * 
 * With this, we'll be able to calculate some simple polynomial functions 
 */

struct IntegrationConfig{
    double upper_limit;
    double lower_limit;
    double delta_x;
};

struct Data{
    double* array;
    int size;
};

IntegrationConfig* create_config(double b, double a, double dx){
    IntegrationConfig* ptr_config;
    ptr_config = (IntegrationConfig*) malloc(sizeof(IntegrationConfig));

    if(ptr_config == NULL){
        printf("ERROR: Dinamic allocation wasn't worked.\n");
        exit(1);
    }

    ptr_config -> upper_limit = b;
    ptr_config -> lower_limit = a;
    ptr_config -> delta_x = dx;

    return ptr_config;
}

Data* create_data(double* array, int size){
    Data* data = (Data*)malloc(sizeof(Data));

    data -> array = array;
    data -> size = size;

    return data;
}

int free_config(IntegrationConfig** ptr_config){
    if(*ptr_config == NULL){
        printf("ERRO: there's not pointer to free.");
        return 0;
    }
    
    free(*ptr_config);
    return 1;
}

int free_data(Data** ptr_data){
    if(*ptr_data == NULL){
        printf("ERRO: there's not pointer to free.");
        return 0;
    }

    free(*ptr_data);
    return 1;
}

double myPow(double x, int n){
    if(n == 0){return 1;}
    else{return x*myPow(x, n-1);}
}

double polynomial(double x, Data data){
    double result = 0;
    for(int i = 0; i < data.size; i++){
        result += data.array[i] * (myPow(x,i));
    }

    return result;
}

/**
 * This numerical integration is a Rieamann Sum.
 */
double riemannIntegral(mathFunc f, IntegrationConfig config, Data data){
    double sum = 0;

    for(double i = config.lower_limit; i <= config.upper_limit; i += config.delta_x){
        double area = f(i, data) * config.delta_x;
        sum += area;
    }
    return sum;
}

/**
 * This numerical integration is a aproximation using trapezes area.
 */
double trapezeIntegral(mathFunc f, IntegrationConfig config, Data data){
    double sum = 0, base_m;

    for(double i = config.lower_limit; i <= config.upper_limit; i += config.delta_x){
        base_m = (f(i, data) + f(i + config.delta_x, data))/2;
        sum += base_m * config.delta_x;
    }

    return sum;
}

#endif