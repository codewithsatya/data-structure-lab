/******************************************************************************

Welcome to GDB Online.
GDB online is an online compiler and debugger tool for C, C++, Python, Java, PHP, Ruby, Perl,
C#, OCaml, VB, Swift, Pascal, Fortran, Haskell, Objective-C, Assembly, HTML, CSS, JS, SQLite, Prolog.
Code, Compile, Run and Debug online from anywhere in world.

*******************************************************************************/
#include <stdio.h>

int main()
{
    int arr[3][3];
    int i,j;
    for(i=0; i<3; i++){
        for(j=0; j<3; j++){
            scanf("%d",&arr[i][j]);
        }
    }
    for(i=0; i<3; i++){
        for(j=0; j<3; j++){
            printf("%d ",arr[i][j]);
        }
        printf("\n");
    }
    for(i=0; i<3; i++){
        for(j=0; j<3; j++){
            printf("%d ",arr[j][i]);
        }
        printf("\n");
    }
    

    return 0;
}
