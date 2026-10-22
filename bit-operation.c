/*


In this we will learn how bitvise operators works in c 
togle a bit 
left shift a bit , 
 right shift a bit 

*/

#include <stdio.h>
#include <stdint.h>

// get a perticular bit 
void getBit(int num, int pos) {
    int bit = (num >> pos) & 1;
    uint8_t new_num = 11;

    printf("The bit at position %d is: %d\n", pos, bit);
}

/* Question : find the number of ones in a number


int findOnes(unsigned int num)
{
   int count = 0;

    for (int i = 0; i < sizeof(num) * 8; i++)
    {
        if ((num >> i) & 1U)
        {
            count++;
        }
    }

    printf("Number of 1 bits: %d\n", count);
    return count;
}
*/

/* use bitwise or to set a bit 
    #define set_bit(num, pos) ((num) |= (1U << pos))
        `uint8_t num = 0x09;  // 00001001
         num |= (1U << 2); ` 

   Use bitwise AND (&) with the inverted mask (~mask).
   #define clear_bit(num, pos) ((num) &= (1U << pos))

   uint8_t num = 0x0D;  // 00001101
    num &= ~(1U << 2);

   #define toggle_bit(num, pos) (num ^= (1U << pos))
   #define left_shift(num, pos) ((num) << (pos))
   #define right_shift(num, pos) ((num) >> (pos))

*/

// no of once in a number 

int main() {
    getBit(1, 0); // Output: The bit at position 0 is: 1
    // int a = 5; // 0101
    // int b = 3; // 0011
    // int c = a & b; // 0001
    // int d = a | b; // 0111
    // int e = a ^ b; // 0110 

    printf("hello dhruv\n");
    
}