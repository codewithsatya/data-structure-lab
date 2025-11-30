#include <stdio.h>

void menu() {
	printf("\nEnter the no. of the operation you Want to perform.\n");
	printf("1. Insert element.\n");
	printf("2. Delete element.\n");
	printf("3. Display Data.\n");
	printf("4. Search a value.\n");
	printf("5. Exit Program.\n");
}

int main()
{
	int rear, front, value, temp, option, size, check;
	check=0;
	rear=0;
	front=0;
	printf("Enter the no. of values you want to insert: ");
	scanf("%d",&size);
	int arr[size];
	while(1) {
		menu();
		scanf("%d",&option);
		switch(option) {
		case 1:
			
			if(rear==size) {
				printf("Stack is full\n");
				break;
			}
			else {
				printf("Enter the value you want to insert: ");
				scanf("%d", &value);
				arr[rear]=value;
				rear++;
				break;
			}
			break;
		case 2:
			
			if((rear==0 && front==0)||front==rear) {
				printf("Queue is empty\n");
				break;
			}
			else {
				temp=arr[front];
				front++;
				break;
			}
			break;
		case 3:
			
			if((rear==0 && front==0)||front==rear) {
				printf("Queue is empty\n");
				break;
			}
			else {
				printf("Data: ");
				for(int i=front; i<rear; i++) {
					printf("%d ", arr[i]);
				}
				break;
			}
			break;
		case 4:
			
			if((rear==0 && front==0)||front==rear) {
				printf("Queue is empty.\n");
				break;
			}
			else {
				printf("Enter the value you want to search: ");
				scanf("%d", &value);
				for(int i=front; i<rear; i++) {
					check=0;
					if(arr[i]==value) {
						printf("%d is present on %d position.\n", value, i);
						break;
					}
					else {
						check=1;
					}
				}
				if(check==1) {
					printf("%d is not present in the record.\n", value);
					break;
				}
				break;
			}
			break;
		case 5:
			
			printf("Thankyou! The program was successfully completed");
			return 0;
			break;
		default:
			printf("Invalid Input\n");
			break;
		}
	}
}
