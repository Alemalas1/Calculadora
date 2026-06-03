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

#ifndef CALCULADORA_H_
#define CALCULADORA_H_

/** @file calculadora.h
 ** @brief Declaraciones publicas de la clase para el manejo de calculadora
 **/

/* === Headers files inclusions ==================================================================================== */

#include <stdint.h>
#include <stdbool.h>

/* === Header for C++ compatibility ================================================================================ */

#ifdef __cplusplus
extern "C" {
#endif

/* === Public macros definitions =================================================================================== */

/* === Public data type declarations =============================================================================== */

/** Tipo de datos para un objeto calculadora */
typedef struct calculadora_s * calculator_t;

/** Tipo de datos para un puntero a funcion de operacion */
typedef int (*operation_func_t)(int, int);

/* === Public variable declarations ================================================================================ */

/* === Public function declarations ================================================================================ */

/**
 * @brief Funcion para crear una calculadora abstracta
 *
 * @return calculator_t Puntero a la calculadora creada
 */
calculator_t CalculatorCreate(void);

/**
 * @brief Funcion para agregar una operacion a la calculadora
 *
 * @param self     Puntero a la calculadora
 * @param operator Caracter que identifica la operacion
 * @param function Puntero a la funcion que implementa la operacion
 * @return true si la operacion fue agregada exitosamente, false en caso contrario
 */
bool CalculatorAddOperation(calculator_t self, char operator, operation_func_t function);

/**
 * @brief Funcion para ejecutar una operacion a partir de una expresion
 *
 * @param self       Puntero a la calculadora
 * @param expresion  Cadena con la expresion a evaluar (ej: "3+5")
 * @return int Resultado de la operacion
 */
int CalculatorCalculate(calculator_t self, const char * expresion);

/* === End of conditional blocks =================================================================================== */

#ifdef __cplusplus
}
#endif

#endif /* CALCULADORA_H_ */
