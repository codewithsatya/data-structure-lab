// 1)Write a program to perform various operations in the list: 
// - Insertion 
// - Deletion 
// - Display
#include <stdio.h>

int main() {
    int arr[100], n = 0, choice, element, i, pos;

    do {
        printf("\n--- List Operations Menu ---\n");
        printf("1. Insertion\n");
        printf("2. Deletion\n");
        printf("3. Display\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {

            case 1:  
                printf("Enter element to insert: ");
                scanf("%d", &element);
                arr[n] = element;
                n++;
                printf("Inserted successfully!\n");
                break;

            case 2:  
                if (n == 0) {
                    printf("List is empty!\n");
                    break;
                }

                printf("Enter element to delete: ");
                scanf("%d", &element);

                pos = -1;
                for (i = 0; i < n; i++) {
                    if (arr[i] == element) {
                        pos = i;
                        break;
                    }
                }

                if (pos == -1) {
                    printf("Element not found!\n");
                } else {
                    for (i = pos; i < n - 1; i++) {
                        arr[i] = arr[i + 1];
                    }
                    n--;
                    printf("Deleted successfully!\n");
                }
                break;

            case 3:  
                if (n == 0) {
                    printf("List is empty!\n");
                } else {
                    printf("List elements: ");
                    for (i = 0; i < n; i++) {
                        printf("%d ", arr[i]);
                    }
                    printf("\n");
                }
                break;

            case 4:
                printf("Exiting...\n");
                break;

            default:
                printf("Invalid choice! Try again.\n");
        }

    } while (choice != 4);

    return 0;
}

// 2)Write a program to find the arithmetic operations on 
// matrices: - Sum and Subtraction - Product of 2 matrices - Transpose of a matrix 
#include <stdio.h>

int main() {
    int a[10][10], b[10][10], sum[10][10], sub[10][10], mul[10][10];
    int transpose[10][10];
    int r1, c1, r2, c2;
    int i, j, k;

    printf("Enter rows and columns of first matrix: ");
    scanf("%d %d", &r1, &c1);

    printf("Enter rows and columns of second matrix: ");
    scanf("%d %d", &r2, &c2);


    printf("\nEnter elements of Matrix A:\n");
    for (i = 0; i < r1; i++)
        for (j = 0; j < c1; j++)
            scanf("%d", &a[i][j]);

    printf("\nEnter elements of Matrix B:\n");
    for (i = 0; i < r2; i++)
        for (j = 0; j < c2; j++)
            scanf("%d", &b[i][j]);

    // Matrix Sum and Subtraction (only if dimensions match)
    if (r1 == r2 && c1 == c2) {

        // SUM
        printf("\n--- Sum of Matrices ---\n");
        for (i = 0; i < r1; i++) {
            for (j = 0; j < c1; j++) {
                sum[i][j] = a[i][j] + b[i][j];
                printf("%d ", sum[i][j]);
            }
            printf("\n");
        }

        // SUBTRACTION
        printf("\n--- Subtraction of Matrices (A - B) ---\n");
        for (i = 0; i < r1; i++) {
            for (j = 0; j < c1; j++) {
                sub[i][j] = a[i][j] - b[i][j];
                printf("%d ", sub[i][j]);
            }
            printf("\n");
        }
    } 
    else {
        printf("\nSum and Subtraction not possible (Matrix size mismatch)\n");
    }

    // PRODUCT OF MATRICES
    if (c1 == r2) {
        printf("\n--- Product of Matrices A * B ---\n");
        for (i = 0; i < r1; i++) {
            for (j = 0; j < c2; j++) {
                mul[i][j] = 0;
                for (k = 0; k < c1; k++) {
                    mul[i][j] += a[i][k] * b[k][j];
                }
                printf("%d ", mul[i][j]);
            }
            printf("\n");
        }
    } 
    else {
        printf("\nMatrix multiplication NOT possible (column of A != row of B)\n");
    }

    // TRANSPOSE OF FIRST MATRIX
    printf("\n--- Transpose of Matrix A ---\n");
    for (i = 0; i < c1; i++) {
        for (j = 0; j < r1; j++) {
            transpose[i][j] = a[j][i];
            printf("%d ", transpose[i][j]);
        }
        printf("\n");
    }

    return 0;
}

//3)Write a Program to sort the list using: - Bubble Sort - Quick Sort - Insertion sort - Merge Sort - Heap Sort 
// Also, find the comparison on the basis of time complexity.
#include <stdio.h>


void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}


void insertionSort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}


int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;

    for (int j = low; j < high; j++) {
        if (arr[j] < pivot) {
            i++;
            int temp = arr[i]; 
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }

    int temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;

    return i + 1;
}

void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}


void merge(int arr[], int l, int m, int r) {
    int n1 = m - l + 1;
    int n2 = r - m;

    int L[n1], R[n2];

    for (int i = 0; i < n1; i++)
        L[i] = arr[l + i];

    for (int j = 0; j < n2; j++)
        R[j] = arr[m + 1 + j];

    int i = 0, j = 0, k = l;

    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {
            arr[k++] = L[i++];
        } else {
            arr[k++] = R[j++];
        }
    }

    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
}

void mergeSort(int arr[], int l, int r) {
    if (l < r) {
        int m = (l + r) / 2;
        mergeSort(arr, l, m);
        mergeSort(arr, m + 1, r);
        merge(arr, l, m, r);
    }
}

void heapify(int arr[], int n, int i) {
    int largest = i;
    int l = 2 * i + 1;
    int r = 2 * i + 2;

    if (l < n && arr[l] > arr[largest])
        largest = l;

    if (r < n && arr[r] > arr[largest])
        largest = r;

    if (largest != i) {
        int temp = arr[i];
        arr[i] = arr[largest];
        arr[largest] = temp;

        heapify(arr, n, largest);
    }
}

void heapSort(int arr[], int n) {
    for (int i = n/2 - 1; i >= 0; i--)
        heapify(arr, n, i);

    for (int i = n - 1; i >= 0; i--) {
        int temp = arr[0];
        arr[0] = arr[i];
        arr[i] = temp;

        heapify(arr, i, 0);
    }
}


void display(int arr[], int n) {
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");
}


int main() {
    int arr[] = {64, 34, 25, 12, 22, 11, 90};
    int n = sizeof(arr) / sizeof(arr[0]);

    int b1[n], b2[n], b3[n], b4[n], b5[n];
    for (int i = 0; i < n; i++) {
        b1[i] = b2[i] = b3[i] = b4[i] = b5[i] = arr[i];
    }

    printf("\nOriginal Array: ");
    display(arr, n);

    bubbleSort(b1, n);
    printf("Bubble Sort: ");
    display(b1, n);

    insertionSort(b2, n);
    printf("Insertion Sort: ");
    display(b2, n);

    quickSort(b3, 0, n - 1);
    printf("Quick Sort: ");
    display(b3, n);

    mergeSort(b4, 0, n - 1);
    printf("Merge Sort: ");
    display(b4, n);

    heapSort(b5, n);
    printf("Heap Sort: ");
    display(b5, n);

    return 0;
}


// Write a program to search the element using: - Linear Search - Binary Search Also, find the comparison on the basis of time complexity
#include <stdio.h>


int linearSearch(int arr[], int n, int key) {
    for (int i = 0; i < n; i++) {
        if (arr[i] == key)
            return i;   
    }
    return -1;          
}


int binarySearch(int arr[], int low, int high, int key) {
    while (low <= high) {
        int mid = (low + high) / 2;

        if (arr[mid] == key)
            return mid;

        else if (key < arr[mid])
            high = mid - 1;

        else
            low = mid + 1;
    }
    return -1; 
}


int main() {
    int arr[] = {5, 10, 20, 30, 40, 50, 60};
    int n = sizeof(arr) / sizeof(arr[0]);

    int key;
    printf("Enter element to search: ");
    scanf("%d", &key);

  
    int pos1 = linearSearch(arr, n, key);
    if (pos1 != -1)
        printf("\nLinear Search: Element found at index %d\n", pos1);
    else
        printf("\nLinear Search: Element not found\n");

  
    int pos2 = binarySearch(arr, 0, n - 1, key);
    if (pos2 != -1)
        printf("Binary Search: Element found at index %d\n", pos2);
    else
        printf("Binary Search: Element not found\n");

    return 0;
}


// 5)Write a program to perform all operations: 
// - For the Stack using an Array. 
// - For the Queue using an Array
// - For the Circular Queue using an Array. 
#include <stdio.h>
#include <stdlib.h>

#define SIZE 5

// -------------------- STACK USING ARRAY --------------------
int stack[SIZE], top = -1;

void push(int x) {
    if (top == SIZE - 1)
        printf("Stack Overflow!\n");
    else {
        stack[++top] = x;
        printf("Pushed %d\n", x);
    }
}

void pop() {
    if (top == -1)
        printf("Stack Underflow!\n");
    else
        printf("Popped %d\n", stack[top--]);
}

void peek() {
    if (top == -1)
        printf("Stack is Empty!\n");
    else
        printf("Top element: %d\n", stack[top]);
}

void displayStack() {
    if (top == -1)
        printf("Stack is Empty!\n");
    else {
        printf("Stack: ");
        for (int i = 0; i <= top; i++)
            printf("%d ", stack[i]);
        printf("\n");
    }
}



// -------------------- QUEUE USING ARRAY --------------------
int queue[SIZE], front = -1, rear = -1;

void enqueue(int x) {
    if (rear == SIZE - 1)
        printf("Queue Overflow!\n");
    else {
        if (front == -1) front = 0;
        queue[++rear] = x;
        printf("Enqueued %d\n", x);
    }
}

void dequeue() {
    if (front == -1 || front > rear)
        printf("Queue Underflow!\n");
    else
        printf("Dequeued %d\n", queue[front++]);
}

void displayQueue() {
    if (front == -1 || front > rear)
        printf("Queue is Empty!\n");
    else {
        printf("Queue: ");
        for (int i = front; i <= rear; i++)
            printf("%d ", queue[i]);
        printf("\n");
    }
}



// -------------------- CIRCULAR QUEUE USING ARRAY --------------------
int cqueue[SIZE], cfront = -1, crear = -1;

void cenqueue(int x) {
    if ((crear + 1) % SIZE == cfront)
        printf("Circular Queue Overflow!\n");
    else {
        if (cfront == -1) cfront = 0;
        crear = (crear + 1) % SIZE;
        cqueue[crear] = x;
        printf("Enqueued %d in Circular Queue\n", x);
    }
}

void cdequeue() {
    if (cfront == -1)
        printf("Circular Queue Underflow!\n");
    else {
        printf("Dequeued %d from Circular Queue\n", cqueue[cfront]);
        if (cfront == crear)
            cfront = crear = -1; // queue becomes empty
        else
            cfront = (cfront + 1) % SIZE;
    }
}

void displayCQueue() {
    if (cfront == -1)
        printf("Circular Queue is Empty!\n");
    else {
        printf("Circular Queue: ");
        int i = cfront;
        while (1) {
            printf("%d ", cqueue[i]);
            if (i == crear) break;
            i = (i + 1) % SIZE;
        }
        printf("\n");
    }
}



// -------------------- MAIN MENU --------------------
int main() {
    int choice, subchoice, val;

    while (1) {
        printf("\n========= MAIN MENU =========\n");
        printf("1. Stack Operations\n");
        printf("2. Queue Operations\n");
        printf("3. Circular Queue Operations\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {

            // STACK MENU
            case 1:
                printf("\n--- Stack Menu ---\n");
                printf("1. Push\n2. Pop\n3. Peek\n4. Display\n");
                printf("Enter option: ");
                scanf("%d", &subchoice);

                switch (subchoice) {
                    case 1: printf("Enter value: "); scanf("%d", &val); push(val); break;
                    case 2: pop(); break;
                    case 3: peek(); break;
                    case 4: displayStack(); break;
                    default: printf("Invalid Option!\n");
                }
                break;


            // QUEUE MENU
            case 2:
                printf("\n--- Queue Menu ---\n");
                printf("1. Enqueue\n2. Dequeue\n3. Display\n");
                printf("Enter option: ");
                scanf("%d", &subchoice);

                switch (subchoice) {
                    case 1: printf("Enter value: "); scanf("%d", &val); enqueue(val); break;
                    case 2: dequeue(); break;
                    case 3: displayQueue(); break;
                    default: printf("Invalid Option!\n");
                }
                break;


            // CIRCULAR QUEUE MENU
            case 3:
                printf("\n--- Circular Queue Menu ---\n");
                printf("1. Enqueue\n2. Dequeue\n3. Display\n");
                printf("Enter option: ");
                scanf("%d", &subchoice);

                switch (subchoice) {
                    case 1: printf("Enter value: "); scanf("%d", &val); cenqueue(val); break;
                    case 2: cdequeue(); break;
                    case 3: displayCQueue(); break;
                    default: printf("Invalid Option!\n");
                }
                break;

            case 4:
                exit(0);

            default:
                printf("Invalid Choice!\n");
        }
    }

    return 0;
}

// Write a program to evaluate the  Postfix Notation.
import java.util.Stack;

public class PostfixEvaluation {
    public static int evaluatePostfix(String exp) {
        Stack<Integer> stack = new Stack<>();

        for (int i = 0; i < exp.length(); i++) {
            char ch = exp.charAt(i);

            // If operand, push to stack
            if (Character.isDigit(ch)) {
                stack.push(ch - '0');
            }
            // Operator encountered
            else {
                int val2 = stack.pop();
                int val1 = stack.pop();

                switch (ch) {
                    case '+': stack.push(val1 + val2); break;
                    case '-': stack.push(val1 - val2); break;
                    case '*': stack.push(val1 * val2); break;
                    case '/': stack.push(val1 / val2); break;
                    case '%': stack.push(val1 % val2); break;
                }
            }
        }
        return stack.pop();
    }

    public static void main(String[] args) {
        String exp = "231*+9-"; // Example: (2 + 3*1) - 9
        System.out.println("Postfix Evaluation: " + evaluatePostfix(exp));
    }
}

