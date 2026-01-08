#ifndef POLY_INTEGRATION_H
#define POLY_INTEGRATION_H

/**
 * ps: I'm learning English, so sorry for grammatical errors.
 * Module: ADT
 * 
 * Objetives:
 * - Create a struct to organize the data
 * - Create auxiliary functions for numerical integration.
 * - Apply calculus concepts
 * 
 * With this, will be possible to calculate simple integrals.
 */

/**
 * Create a struct to store data
 */
typedef struct Data Data;

/**
 * Define a function to create a Data.
 * 
 * @param *array        The polynomial coeficients
 */
Data* create_data(double* array, int size);

/**
 * Defining a function to release memory
 */
int free_data(Data** data);

//--------//

 /**
 * Create a strutc to store integration data
 */
typedef struct IntegrationConfig IntegrationConfig;

/**
 * Defining a function to create a IntegrationConfig
 * 
 * @param upper_limit         The upper bound for integration
 * @param lower_limit         The lower bound for integration
 * @param delta_x             The step size between two values of x
 */
IntegrationConfig* create_config(double upper_limit, double lower_limit, double delta_x);

/**
 * Defining a function to release memory
 */
int free_config(IntegrationConfig** config);

//--------//

 /*
 * Typdef for a fuction pointer that takes a double value and returns a double value.
 */
typedef double (*mathFunc)(double, Data);

//--------//

/**Defining a function Integral in which:
 * @param f                The function f:R->R
 * @param config           The struct with data for integration
 * @param data             The struct with data for function
 */
double riemannIntegral(mathFunc f, IntegrationConfig config, Data data);

/**Defining a function Integral in which:
 * @param f                The function f:R->R
 * @param config           The struct with data for integration
 * @param data             The struct with data for function
 */
double trapezeIntegral(mathFunc f, IntegrationConfig config, Data data);

//--------//
/**
 * Evalutes a simple power function.
 * 
 * @param x       The mantissa
 * @param n       The expoent
 */
double myPow(double x, int n);

//--------//

/*
 * Evalutes a polynomial function.
 *
 * The coeficientes are stored in the array such as:
 * array[0] -> a0 (constant)
 * array[1] -> a1 * x1
 * array[n] -> an * xn^n
 * 
 * @param *array         The coeficients pointer
 * @param x              The value to put in function
 * @param size_array     The size of array
 */
double polynomial(double x, Data data);
#endif
