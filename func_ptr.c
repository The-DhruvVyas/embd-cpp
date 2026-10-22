

/*==========================================================*/
/* Question: function pointers
function pointers does not have any body */

// #include <stdio.h>
// #include <stdint.h>
// int print_hello(int a, int b ){
//     int c = a+b;
//     printf("Hello Dhruv \n ");
//     return c;
    
// }

// int main()
// {
//     int (*func_ptr) (int a, int b);
    
//     func_ptr = print_hello;
    
//     int c = func_ptr(2, 6); //call thr
//     printf("%d ", c);

//     return 0;
// }

/*==========================================================*/

/* Implementation of callback function 
you can pass a function pointer as an argument to another function.
*/

#include <stdio.h>
typedef int mynumber;


void my_callback (){
    printf("hello from callback function \n");

}

void data_processing(void (*callback)(void))
{
    printf("invoking your callback function \n");
    callback();
}

int main()
{
    mynumber num = 10;
    printf("my number is %u \n", num);

data_processing(my_callback);
printf("%u", my_callback);
    return 0;
}