#include<stdio.h>
#include<conio.h>
#include<process.h>
void insertstart();
void insertmid();
void display();
void delend();
void delmid();
void delstart();
struct list{
    int num;
    struct linklist*next;
};
struct linklist*ptr,*head,*start,*ptr1,*temp;
