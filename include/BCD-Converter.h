/**
 * @file BCD-Converter.h
 * @author Reginald Felix Danendra (https://github.com/RFelixD)
 * @brief Library for convert integer to BCD (Binary Coded Decimal)
 * @version 0.1.0
 * @date 2026-12-29
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#pragma once

#ifdef __cplusplus
extern "C" {
#endif
  
/**
 * @brief Convert unsigned integer to BCD
 * 
 * @param number Non negative integer less than 100,000,000 for 32 bits system
 * 
 * @return unsigned int - 
 *         if number < 100,000,000 return BCD equivalent of the number 
 *         else return 0
 */
static inline unsigned int to_bcd(unsigned int number){
    /*
     * Prevent overflow
     * 
     * For 32 bits system it only contain maximum 8 digits bcd
     * hence the maximum unsigned integer is 99999999
     * 
     */
    if (number > 99999999) {
        return 0;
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
    while (number > 0) {
        bcd |= (number % 10) << (shift);
        number /= 10;
        shift += 4;
    }
    return bcd;
}

#ifdef __cplusplus
}
#endif