#include <stdio.h>
#include <setjmp.h>

jmp_buf jumpBuffer; 

void divide(int a, int b) {
    if (b == 0) {
        printf("Exception: Division by zero!\n");
        longjmp(jumpBuffer, 1); 
    }
    printf("Result = %d\n", a / b);
}

int main() {
    int num1 = 10, num2 = 0;

    if (setjmp(jumpBuffer) == 0) {
        
        divide(num1, num2);
        printf("Division successful.\n");
    } else {
        
        printf("Error handled in main.\n");
    }

    printf("Program continues normally...\n");
    return 0;
}
