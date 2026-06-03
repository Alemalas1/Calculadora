/*********************************************************************************************************************
Copyright 2016-2025, Alejandro Malaspina <alejandrotrc1@gmail.com>

Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated
documentation files (the "Software"), to deal in the Software without restriction, including without limitation the
rights to use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of the Software, and to permit
persons to whom the Software is furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all copies or substantial portions of the
Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE
WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR
COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR
OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

SPDX-License-Identifier: MIT
*********************************************************************************************************************/

/** @file main.c
 ** @brief Programa principal de prueba para la calculadora
 **/

/* === Headers files inclusions ==================================================================================== */

#include "calculadora.h"
#include <stdio.h>

/* === Macros definitions ========================================================================================== */

/* === Private data type declarations ============================================================================== */

/* === Private function declarations =============================================================================== */

/**
 * @brief Funcion para sumar dos operandos
 *
 * @param a Primer operando
 * @param b Segundo operando
 * @return int Resultado de la suma
 */
static int OperationAdd(int a, int b);

/**
 * @brief Funcion para restar dos operandos
 *
 * @param a Primer operando
 * @param b Segundo operando
 * @return int Resultado de la resta
 */
static int OperationSubtract(int a, int b);

/**
 * @brief Funcion para multiplicar dos operandos
 *
 * @param a Primer operando
 * @param b Segundo operando
 * @return int Resultado de la multiplicacion
 */
static int OperationMultiply(int a, int b);

/**
 * @brief Funcion para dividir dos operandos
 *
 * @param a Primer operando
 * @param b Segundo operando
 * @return int Resultado de la division
 */
static int OperationDivide(int a, int b);

/* === Private variable definitions ================================================================================ */

/* === Public variable definitions ================================================================================= */

/* === Private function definitions ================================================================================ */

static int OperationAdd(int a, int b) {
    return a + b;
}

static int OperationSubtract(int a, int b) {
    return a - b;
}

static int OperationMultiply(int a, int b) {
    return a * b;
}

static int OperationDivide(int a, int b) {
    if (b == 0) {
        printf("Error: Division por cero\r\n");
        return 0;
    }
    return a / b;
}

/* === Public function implementation ============================================================================== */

/**
 * @brief Funcion principal del programa de prueba
 *
 * @return int 0 si se ejecuto correctamente, -1 en caso de error
 */
int main(void) {

    static const char suma[] = "10+5";
    static const char resta[] = "10-5";
    static const char producto[] = "10*5";
    static const char division[] = "10/5";

    calculator_t calculadora = CalculatorCreate();

    if (calculadora == NULL) {
        printf("Error al crear la calculadora\r\n");
        return -1;
    } else {
        printf("Calculadora creada\r\n");
    }

    CalculatorAddOperation(calculadora, '+', OperationAdd);
    CalculatorAddOperation(calculadora, '-', OperationSubtract);
    CalculatorAddOperation(calculadora, '*', OperationMultiply);
    CalculatorAddOperation(calculadora, '/', OperationDivide);

    printf("%s=%d\r\n", suma, CalculatorCalculate(calculadora, suma));
    printf("%s=%d\r\n", resta, CalculatorCalculate(calculadora, resta));
    printf("%s=%d\r\n", producto, CalculatorCalculate(calculadora, producto));
    printf("%s=%d\r\n", division, CalculatorCalculate(calculadora, division));

    return 0;
}

/* === End of documentation ======================================================================================== */
