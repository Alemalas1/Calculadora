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

/** @file calculadora.c
 ** @brief Implementacion privada de la clase para el manejo de calculadora
 **/

/* === Headers files inclusions ==================================================================================== */

#include "calculadora.h"
#include <stdlib.h>
#include <string.h>

/* === Macros definitions ========================================================================================== */

/** @brief Cantidad maxima de operaciones que se pueden registrar en la calculadora */
#ifndef OPERATION_MAX
#define OPERATION_MAX 16
#endif

/* === Private data type declarations ============================================================================== */

/** Puntero a una estructura de operacion */
typedef struct operation_s * operation_t;

/** Estructura para una operacion registrada en la calculadora */
struct operation_s {
    char operator;
    operation_func_t function;
    operation_t next;
};

/** Estructura del objeto calculadora */
struct calculadora_s {
    operation_t operations;
};

/* === Private function declarations =============================================================================== */

/**
 * @brief Busca una operacion por su operador
 *
 * @param self     Puntero a la calculadora
 * @param operator Caracter del operador a buscar
 * @return operation_t Puntero a la operacion encontrada o NULL si no existe
 */
static operation_t FindOperation(calculator_t self, char operator);

/**
 * @brief Cuenta la cantidad de operaciones registradas
 *
 * @param self Puntero a la calculadora
 * @return int Cantidad de operaciones registradas
 */
static int CountOperations(calculator_t self);

/* === Private variable definitions ================================================================================ */

/* === Public variable definitions ================================================================================= */

/* === Private function definitions ================================================================================ */

static operation_t FindOperation(calculator_t self, char operator) {
    operation_t current = self->operations;
    while (current != NULL) {
        if (current->operator == operator) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

static int CountOperations(calculator_t self) {
    int count = 0;
    operation_t current = self->operations;
    while (current != NULL) {
        count++;
        current = current->next;
    }
    return count;
}

/* === Public function implementation ============================================================================== */

calculator_t CalculatorCreate(void) {
    calculator_t self = malloc(sizeof(struct calculadora_s));
    if (self) {
        self->operations = NULL;
    }
    return self;
}

bool CalculatorAddOperation(calculator_t self, char operator, operation_func_t function) {
    if (!self || !function || FindOperation(self, operator)) {
        return false;
    }
    if (CountOperations(self) >= OPERATION_MAX) {
        return false;
    }
    operation_t operation = malloc(sizeof(struct operation_s));
    if (operation) {
        operation->operator = operator;
        operation->function = function;
        operation->next = self->operations;
        self->operations = operation;
        return true;
    }
    return false;
}

int CalculatorCalculate(calculator_t self, const char * expresion) {
    int a = 0;
    int b = 0;
    char operator = 0;
    int result = 0;

    if (!self || !expresion) {
        return 0;
    }
    for (size_t i = 0; i < strlen(expresion); i++) {
        if ((expresion[i] < '0') || (expresion[i] > '9')) {
            operator = expresion[i];
            a = atoi(expresion);
            b = atoi(expresion + i + 1);
            break;
        }
    }

    operation_t operation = FindOperation(self, operator);
    if (operation) {
        result = operation->function(a, b);
    }
    return result;
}

/* === End of documentation ======================================================================================== */
