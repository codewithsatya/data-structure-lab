// #include <stdio.h>

// int main()
// {
//     int arr[3][3];
//     int arr1[3][3];
//     int total[3][3];
//     int i,j;
//     for(i=0; i<3; i++){
//         for(j=0; j<3; j++){
//             scanf("%d",&arr[i][j]);
//         }
//     }
//     for(i=0; i<3; i++){
//         for(j=0; j<3; j++){
//             printf("%d ", arr[i][j]);
//         }
//         printf("\n");
//     }
    
//     for(i=0; i<3; i++){
//         for(j=0; j<3; j++){
//             scanf("%d",&arr1[i][j]);
//         }
//     }
//     for(i=0; i<3; i++){
//         for(j=0; j<3; j++){
//             printf("%d ", arr1[i][j]);
//         }
//         printf("\n");
//     }
//     for(i=0; i<3; i++){
//         for(j=0; j<3; j++){
//             total[i][j]=arr[i][j]+arr1[i][j];
//         }
//     }
//      for(i=0; i<3; i++){
//         for(j=0; j<3; j++){
//             printf("%d ", total[i][j]);
//         }
//         printf("\n");
//     }
    

//     return 0;
// }


#include <stdio.h>

void menu() {
	printf("\nEnter the no. of the operation you Want to perform.\n");
	printf("1. Enter The element in the Beginning.\n");
	printf("2. Enter The element at the Middle.\n");
	printf("3. Enter The element in the End.\n");
	printf("4. Delete element from the Beginning.\n");
	printf("5. Delete element from the Middle.\n");
	printf("6. Delete element from the End.\n");
	printf("7. Display Data\n");
	printf("8. Search a value\n");
	printf("9. Exit Program\n");
}


int main()
{
	printf("Enter the no. of element you want to add: ");
	int size,value, pos, temp;
	scanf("%d",&size);
	int arr[size];
	int option, i;
	int n=0;
	int swap=0;
	int check, first, last, mid;
	while(1) {
		menu();
		scanf("%d",&option);
		switch (option) {
		case 1:
			for(i=0; i<size; i++) {
				if(n<size) {
					printf("\nEnter Value you want to Store: ");
					scanf("%d",&value);
					for(i=n; i>0; i--) {
						arr[i]=arr[i-1];
					}
					arr[0]=value;
					n++;
					break;

				}
				else {
					printf("Storage is Full\n");
					break;
				}
			}
			break;
		case 3:
			for(i=0; i<size; i++) {
				if(n<size) {
					printf("\nEnter Value you want to Store: ");
					scanf("%d",&value);
					arr[n]=value;
					n++;
					break;
				}
				else {
					printf("Storage is full\n");
					break;
				}
			}
			break;
		case 2:
			for(i=0; i<size; i++) {
				if(n<size) {
					printf("\nEnter place in no. at which you want to store the value: ");
					scanf("%d",&pos);
					printf("\nEnter Value you want to Store: ");
					scanf("%d",&value);
					for(i=n; i>=pos; i--) {
						arr[i]=arr[i-1];
					}
					if(n<pos) {
						arr[n]=value;
						n++;
						printf("Place is invalid and value stored in the storage\n");
						break;
					}
					else {
						arr[pos]=value;
						n++;
						break;
					}
					break;
				}
				else {
					printf("Storage is Full\n");
					break;
				}
			}
			break;
		case 7:
			if(n==0) {
				printf("Array is Empty");
				break;
			}
			else {
				printf("Data: ");
				for(i=0; i<n; i++) {
					printf("%d ",arr[i]);
				}
				break;
			}
		case 4:
			if(n==0) {
				printf("Array is Empty");
				break;
			}
			else {
				for(i=0; i<n; i++) {
					arr[i]=arr[i+1];
				}
				printf("First element is Successfully Deleted");
				n--;
				break;
			}
			break;
		case 5:
			if(n==0) {
				printf("Array is Empty");
			}
			else {
				printf("\nEnter place in no. of the value you want to delete: ");
				scanf("%d",&pos);
				if(pos<n) {
					for(i=pos; i<n; i++) {
						arr[i]=arr[i+1];
					}
					printf("%d element is Successfully Deleted", pos);
					n--;
					break;
				}
				else {
					printf("Invalid Place");
					// 	temp=arr[pos];
					// 	n--;
					break;
				}
			}
			break;
		case 6:
			if(n==0) {
				printf("Array is Empty");
			}
			else {
				temp=arr[n-1];
				printf("Last element is Successfully Deleted");
				n--;
				break;
			}
			break;
		case 11:
			printf("\nThankyou, The program is closed.");
			return 0;
			break;
		case 8:
			if(n==0) {
				printf("Array is empty");
			}
			else {
				printf("\nEnter Value you want to search: ");
				scanf("%d",&value);
				if(n>5) {
				    printf("your data is getting sort\n");
					for(i=0; i<n; i++) {
						for (int j=i+1; j<n; j++) {
							if(arr[i]>arr[j]) {
								swap=arr[i];
								arr[i]=arr[j];
								arr[j]=swap;
							}
						}
					}
					first=0;
					last=n-1;
					while(first<=last) {
						mid=(first+last)/2;
						if(arr[mid]==value) {
							printf("%d is present in the data on %d place", value, mid);
							break;
						}
						else if(arr[mid]>value) {
							last=mid-1;
						}
						else {
							first=mid+1;
						}
					}
					if(first>last) {
							printf("value is not present in the data");
						}
				}
				else {
					for(i=0; i<n; i++) {
						check=0;
						if(arr[i]==value) {
							printf("%d is present in the data on %d place", value, i);
							break;
						}
						else {
							check=1;
						}

					}
					if(check==1) {
						printf("value is not present in the data");
						break;
					}
				}

			}
			break;
		default:
			printf("\nInvalid Option");
			break;
		}
	}
}
