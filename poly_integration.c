#include <stdio.h>
#include <stdlib.h>
#include <math.h>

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

IntegrationConfig* create_config(double b, double a, double dx){
    IntegrationConfig* ptr_config;
    ptr_config = (IntegrationConfig*) malloc(sizeof(IntegrationConfig));

    if(ptr_config == NULL){
        printf("ERROR: Dinamic allocation wasn't worked.\n");
        exit(1);
    }
    if(dx < pow(10, -6)){
        printf("ERROR: step size equal 0.");
        exit(1);
    }

    ptr_config -> upper_limit = b;
    ptr_config -> lower_limit = a;
    ptr_config -> delta_x = fabs(dx);

    return ptr_config;
}

Data* create_data(double* array, int size){
    Data* ptr_data = (Data*)malloc(sizeof(Data));

    if(ptr_data == NULL){
        printf("ERROR: Dinamic allocation wasn't worked.\n");
        exit(1);
    }

    ptr_data -> array = array;
    ptr_data -> size = size;

    return ptr_data;
}

int free_config(IntegrationConfig** ptr_config){
    if(*ptr_config == NULL){
        printf("ERRO: there's not pointer to free.");
        return 0;
    }
    
    free(*ptr_config);
    *ptr_config = NULL;

    return 1;
}

int free_data(Data** ptr_data){
    if(*ptr_data == NULL){
        printf("ERRO: there's not pointer to free.");
        return 0;
    }

    free(*ptr_data);
    *ptr_data = NULL;
    return 1;
}

double polynomial(double x, Data* data){
    double result = 0.0;
    for(int i = 0; i < data -> size; i++){
        result += data -> array[i] * (pow(x,i));
    }
 
    return result;
}

/**
 * This numerical integration is a Rieamann Sum.
 */
double riemannIntegral(mathFunc f, IntegrationConfig config, Data data){
    double sum = 0.0, j = config.lower_limit;
    int signal = 1; /*Integral's signal*/
    
    if(config.upper_limit < config.lower_limit){
        double t;
        t = config.upper_limit;
        config.upper_limit = config.lower_limit;
        config.lower_limit = t;
        signal = -1;
    }
    
    /*Number of interations*/
    int n = (config.upper_limit - config.lower_limit)/config.delta_x;
    
    for(double i = 0; i < n; i++){
        double area = f(j, &data) * config.delta_x;
        
        sum += area;
        j += config.delta_x;
    }
    return (signal * sum);
}

/**
 * This numerical integration is a aproximation using trapezes area.
 */
double trapezeIntegral(mathFunc f, IntegrationConfig config, Data data){
    double sum = 0, base_m, j = config.lower_limit;
    int signal = 1;

    if(config.upper_limit < config.lower_limit){
        double t;
        t = config.upper_limit;
        config.upper_limit = config.lower_limit;
        config.lower_limit = t;
        signal = -1;
    }

    /*Number of interations*/
    int n = (config.upper_limit - config.lower_limit)/config.delta_x;

    for(int i = 0; i < n; i ++){
        base_m = (f(j, &data) + f(j + config.delta_x, &data))/2;
        
        sum += base_m * config.delta_x;
        j += config.delta_x;
    }

    return (signal * sum);
}