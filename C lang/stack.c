#include<stdio.h>
#define MAX 50
int main(){
    int stack[MAX],reverse[MAX];
    int n,i;
    printf("enter number of element");
    scanf("%d",&n);
    printf("enter %d elemnt \n",n);
    for(i=0;i<n;i++){
        scanf("%d",&stack[i]);
    }
    for(i=0;i<n;i++){
        printf("%d",reverse[i]);
    }
    printf("\n");
    return 0;
}