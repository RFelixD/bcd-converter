/**
 * @file BCD-Converter.h
 * @author Reginald Felix Danendra (https://github.com/RFelixD)
 * @brief Library for convert integer to BCD (Binary Coded Decimal)
 * @version 1.0.0
 * @date 2026-12-29
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#pragma once
#include <esp_err.h>
#include <stddef.h>
#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif
  
/**
 * @brief BCD-Converter Response
 * 
 * message: message of the response
 * status: status of the response
 * index_error: index of the error if any, -1 if no error
 * 
 */
typedef struct {
    char message[96];
    esp_err_t status;
    int index_error;
} BCDConverter_function_response;


/**
 * @brief Convert unsigned integer to BCD
 * 
 * @param number pointer of non negative integer less than 100,000,000 for 32 bits system
 * @return BCDConverter_function_response message and status of the conversion
 */
static inline BCDConverter_function_response to_bcd(unsigned int* number){
    BCDConverter_function_response response_value;
    response_value.index_error = -1;

    /*
     * Check if number is NULL
     * 
     */
    if (number == NULL) {
        snprintf(response_value.message, sizeof(response_value.message), "Input number cannot be NULL");
        response_value.status = ESP_ERR_INVALID_ARG;

        return response_value;
    }

    /*
     * Prevent overflow
     * 
     * For 32 bits system it only contain maximum 8 digits bcd
     * hence the maximum unsigned integer is 99999999
     * 
     */
    if (*number > 99999999) {
        snprintf(response_value.message, sizeof(response_value.message), "Input number must be less than 100,000,000");
        response_value.status = ESP_ERR_INVALID_ARG;

        return response_value;
    }

    /*
     * Variable declaration or inizialitation
     * 
     * bcd variable contain the final result of the conversion
     * shift variable is used to shift the bits to the left
     * 
     */
    unsigned int
        bcd = 0,
        shift = 0;
    
    /*
     * Convert unsigned integer to BCD
     * 
     * We know BCD convertion is like this
     * 188 (10) = 0001 1000 1000 (BCD)
     * 642 (10) = 0110 0100 0010 (BCD)
     * 
     * We know that integer equivalent can write like this
     * 188 (10) = 100 + 80 + 8 (10)
     * 642 (10) = 600 + 40 + 2 (10)
     * 
     * Hence we know there is a similarity between 
     * that equivalent and BCD number
     * 188 (10) = 0001 1000 1000 (BCD)
     *          =  100+  80+   8 (10) 
     * 
     * And how do we compute it?
     * It is easy 
     * 
     * 188 % 10 = 8 (units)
     * Then 188/10 = 18 
     * 
     * 18 % 10 = 8 (tens)
     * Then 18 / 10 = 1
     * 
     * 1 % 10 = 1 (hundreds)
     * Then 1 / 10 = 0
     * 
     * units 8 (10)     = 0000 0000 1000 (BCD)
     * tens 8  (10)     = 0000 0000 1000 (BCD)
     * hundreds 1 (10)  = 0000 0000 0001 (BCD)
     * 
     * The rule is like this
     * units        left shift by   0
     * tens         left shift by   4
     * hundreds     left shift by   8
     * thousands    left shift by   12
     * and so on
     * 
     * Then by applying that rule we get
     * units 8 (10)     = 0000 0000 1000 (BCD)
     * tens 8  (10)     = 0000 1000 0000 (BCD) left shift by 4
     * hundreds 1 (10)  = 0001 0000 0000 (BCD) left shift by 8
     * 
     * Then just sum all of it using OR Bitwise operator
     * units 8 (10)     = 0000 0000 1000 (BCD)
     * tens 8  (10)     = 0000 1000 0000 (BCD)
     * hundreds 1 (10)  = 0001 0000 0000 (BCD) 
     * --------------------------------------- (ORL)
     * 188 (10)         = 0001 1000 1000 (BCD)
     * 
     */
    while (*number > 0) {
        bcd |= (*number % 10) << (shift);
        *number /= 10;
        shift += 4;
    }

    *number = bcd;
    
    snprintf(response_value.message, sizeof(response_value.message), "Success convert number to BCD");
    response_value.status = ESP_OK;

    return response_value;
}

/**
 * @brief Convert an array of unsigned integers to BCD from specific range of index
 * 
 * @param data pointer of array to be converted to BCD
 * @param from_index starting index of the array to be converted
 * @param to_index last index of the array to be converted
 * @return BCDConverter_function_response 
 */
static inline BCDConverter_function_response to_bcd_bulk_from_index(unsigned int* data[], int from_index, int to_index){
    BCDConverter_function_response response_value;
    response_value.index_error = -1;

    /*
     * Check if from_index is less than 0
     *
     */
    if (from_index < 0) {
        snprintf(response_value.message, sizeof(response_value.message), "From index cannot be less than 0");
        response_value.status = ESP_ERR_INVALID_ARG;

        return response_value;
    }

    /*
     * Check if to_index is less than or equal to from_index
     *
     */
    if (to_index <= from_index) {
        snprintf(response_value.message, sizeof(response_value.message), "To index must be greater than from index");
        response_value.status = ESP_ERR_INVALID_ARG;

        return response_value;
    }

    /*
     * Check if data is NULL
     * 
     */
    if (data == NULL) {
        snprintf(response_value.message, sizeof(response_value.message), "Input data cannot be NULL");
        response_value.status = ESP_ERR_INVALID_ARG;

        return response_value;
    }

    /*
     * Test the data array
     * 
     * If any error occurs in the conversion, 
     * it will return the error message and index of the error
     * no data will be converted to BCD if any error occurs
     * 
     */
    for(int i = from_index; i < to_index; i++){
        if (data[i] == NULL) {
            snprintf(response_value.message, sizeof(response_value.message), "Input data at index %d is NULL", i);
            response_value.status = ESP_ERR_INVALID_ARG;
            response_value.index_error = i;

            return response_value;
        }

        if (*data[i] > 99999999) {
            snprintf(response_value.message, sizeof(response_value.message), "Input data at index %d is too large for BCD conversion", i);
            response_value.status = ESP_ERR_INVALID_ARG;
            response_value.index_error = i;

            return response_value;
        }
    }

    /*
     * Convert the data array to BCD
     * 
     */
    for(int i = from_index; i < to_index; i++){
        response_value = to_bcd(data[i]);
    }

    snprintf(response_value.message, sizeof(response_value.message), "Success convert array of numbers to BCD");
    response_value.status = ESP_OK;

    return response_value;
}

/**
 * @brief Convert an array of unsigned integers to BCD
 * 
 * @param data pointer of array to be converted to BCD
 * @param size size of the array
 * @return BCDConverter_function_response message and status of the conversion
 */
static inline BCDConverter_function_response to_bcd_bulk(unsigned int* data[], int size){
    BCDConverter_function_response response_value;
    response_value.index_error = -1;
    if (size <= 0) {
        snprintf(response_value.message, sizeof(response_value.message), "Size must be greater than 0");
        response_value.status = ESP_ERR_INVALID_ARG;

        return response_value;
    }
    return to_bcd_bulk_from_index(data, 0, size);
}

#ifdef __cplusplus
}
#endif