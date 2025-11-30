// Write a program to perform the operations of the linked list: - Insertion - Deletion - Display

#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* next;
};

struct Node* head = NULL;

// Function to insert at the end
void insert(int value) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = value;
    newNode->next = NULL;

    if (head == NULL) {
        head = newNode;
        return;
    }

    struct Node* temp = head;
    while (temp->next != NULL) {
        temp = temp->next;
    }

    temp->next = newNode;
}

// Function to delete a value
void delete(int value) {
    struct Node *temp = head, *prev = NULL;

    if (temp != NULL && temp->data == value) {
        head = temp->next;
        free(temp);
        return;
    }

    while (temp != NULL && temp->data != value) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Value not found!\n");
        return;
    }

    prev->next = temp->next;
    free(temp);
}

// Function to display the list
void display() {
    struct Node* temp = head;

    if (temp == NULL) {
        printf("List is empty.\n");
        return;
    }

    printf("Linked List: ");
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

int main() {
    int choice, value;

    while (1) {
        printf("\n--- Linked List Menu ---\n");
        printf("1. Insert\n");
        printf("2. Delete\n");
        printf("3. Display\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value to insert: ");
                scanf("%d", &value);
                insert(value);
                break;

            case 2:
                printf("Enter value to delete: ");
                scanf("%d", &value);
                delete(value);
                break;

            case 3:
                display();
                break;

            case 4:
                exit(0);

            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}

// Write a program to perform the operations of the Circular 
// linked list: - Insertion - Deletion - Display 
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *next;
};

struct Node *head = NULL;

// Insert at end
void insert(int value) {
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    newNode->data = value;

    if (head == NULL) {
        head = newNode;
        newNode->next = head;
        return;
    }

    struct Node *temp = head;
    while (temp->next != head) {
        temp = temp->next;
    }

    temp->next = newNode;
    newNode->next = head;
}

// Delete a node by value
void delete(int value) {
    if (head == NULL) {
        printf("List is empty\n");
        return;
    }

    struct Node *temp = head, *prev = NULL;

    // Case: deleting head node
    if (temp->data == value) {
        if (temp->next == head) { 
            free(head);
            head = NULL;
            return;
        }

        // Move to last node
        while (temp->next != head) {
            temp = temp->next;
        }

        temp->next = head->next;
        free(head);
        head = temp->next;
        return;
    }

    // Case: deleting any other node
    prev = head;
    temp = head->next;

    while (temp != head && temp->data != value) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == head) {
        printf("Value not found\n");
        return;
    }

    prev->next = temp->next;
    free(temp);
}

// Display circular linked list
void display() {
    if (head == NULL) {
        printf("List is empty\n");
        return;
    }

    struct Node *temp = head;

    printf("Circular Linked List: ");
    do {
        printf("%d -> ", temp->data);
        temp = temp->next;
    } while (temp != head);

    printf("(back to head)\n");
}

int main() {
    int choice, value;

    while (1) {
        printf("\n--- Circular Linked List Menu ---\n");
        printf("1. Insert\n");
        printf("2. Delete\n");
        printf("3. Display\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value to insert: ");
                scanf("%d", &value);
                insert(value);
                break;

            case 2:
                printf("Enter value to delete: ");
                scanf("%d", &value);
                delete(value);
                break;

            case 3:
                display();
                break;

            case 4:
                exit(0);

            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}

//write a program to perform all operations: - For Stack using Linked List. - For Queue using Linked List - For Circular Queue using Linked List 
#include <stdio.h>
#include <stdlib.h>

// ================= STACK USING LINKED LIST =================
struct Stack {
    int data;
    struct Stack *next;
};
struct Stack *top = NULL;

void push(int value) {
    struct Stack *newNode = (struct Stack*)malloc(sizeof(struct Stack));
    newNode->data = value;
    newNode->next = top;
    top = newNode;
}

void pop() {
    if (top == NULL) {
        printf("Stack Underflow\n");
        return;
    }
    struct Stack *temp = top;
    printf("Popped: %d\n", temp->data);
    top = top->next;
    free(temp);
}

void displayStack() {
    struct Stack *temp = top;
    printf("Stack: ");
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

// ================= QUEUE USING LINKED LIST =================
struct Queue {
    int data;
    struct Queue *next;
};
struct Queue *front = NULL, *rear = NULL;

void enqueue(int value) {
    struct Queue *newNode = (struct Queue*)malloc(sizeof(struct Queue));
    newNode->data = value;
    newNode->next = NULL;

    if (rear == NULL) {
        front = rear = newNode;
        return;
    }
    rear->next = newNode;
    rear = newNode;
}

void dequeue() {
    if (front == NULL) {
        printf("Queue Underflow\n");
        return;
    }

    struct Queue *temp = front;
    printf("Dequeued: %d\n", temp->data);
    front = front->next;
    if (front == NULL) rear = NULL;
    free(temp);
}

void displayQueue() {
    struct Queue *temp = front;
    printf("Queue: ");
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

// ========== CIRCULAR QUEUE USING LINKED LIST ==============
struct CQueue {
    int data;
    struct CQueue *next;
};
struct CQueue *cfront = NULL, *crear = NULL;

void cenqueue(int value) {
    struct CQueue *newNode = (struct CQueue*)malloc(sizeof(struct CQueue));
    newNode->data = value;

    if (cfront == NULL) {
        cfront = crear = newNode;
        newNode->next = cfront;
        return;
    }

    crear->next = newNode;
    crear = newNode;
    crear->next = cfront;
}

void cdequeue() {
    if (cfront == NULL) {
        printf("Circular Queue Underflow\n");
        return;
    }

    if (cfront == crear) {
        printf("Dequeued: %d\n", cfront->data);
        free(cfront);
        cfront = crear = NULL;
        return;
    }

    struct CQueue *temp = cfront;
    printf("Dequeued: %d\n", temp->data);

    cfront = cfront->next;
    crear->next = cfront;
    free(temp);
}

void displayCQueue() {
    if (cfront == NULL) {
        printf("Circular Queue is Empty\n");
        return;
    }

    struct CQueue *temp = cfront;
    printf("Circular Queue: ");

    do {
        printf("%d -> ", temp->data);
        temp = temp->next;
    } while (temp != cfront);

    printf("(back to front)\n");
}

// ======================= MAIN MENU ==========================
int main() {
    int choice, value;

    while (1) {
        printf("\n====== MENU ======\n");
        printf("1. Stack Push\n");
        printf("2. Stack Pop\n");
        printf("3. Stack Display\n");
        printf("4. Queue Enqueue\n");
        printf("5. Queue Dequeue\n");
        printf("6. Queue Display\n");
        printf("7. Circular Queue Enqueue\n");
        printf("8. Circular Queue Dequeue\n");
        printf("9. Circular Queue Display\n");
        printf("10. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: printf("Enter value: "); scanf("%d", &value); push(value); break;
            case 2: pop(); break;
            case 3: displayStack(); break;

            case 4: printf("Enter value: "); scanf("%d", &value); enqueue(value); break;
            case 5: dequeue(); break;
            case 6: displayQueue(); break;

            case 7: printf("Enter value: "); scanf("%d", &value); cenqueue(value); break;
            case 8: cdequeue(); break;
            case 9: displayCQueue(); break;

            case 10: exit(0);

            default: printf("Invalid choice!\n");
        }
    }
    return 0;
}

// Write a program to perform concatenation of two linked lists.
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *next;
};

// Function to create a new node
struct Node* createNode(int value) {
    struct Node *newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = value;
    newNode->next = NULL;
    return newNode;
}

// Function to insert node at end of list
void insertEnd(struct Node **head, int value) {
    struct Node *newNode = createNode(value);

    if (*head == NULL) {
        *head = newNode;
        return;
    }

    struct Node *temp = *head;
    while (temp->next != NULL)
        temp = temp->next;

    temp->next = newNode;
}

// Function to display list
void display(struct Node *head) {
    struct Node *temp = head;
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

// Function to concatenate list2 at end of list1
struct Node* concatenate(struct Node *list1, struct Node *list2) {
    if (list1 == NULL) return list2;
    if (list2 == NULL) return list1;

    struct Node *temp = list1;
    while (temp->next != NULL)
        temp = temp->next;

    temp->next = list2;
    return list1;
}

// Main Function
int main() {
    struct Node *list1 = NULL, *list2 = NULL;

    int n1, n2, value;

    printf("Enter number of elements in List 1: ");
    scanf("%d", &n1);

    printf("Enter elements of List 1:\n");
    for (int i = 0; i < n1; i++) {
        scanf("%d", &value);
        insertEnd(&list1, value);
    }

    printf("Enter number of elements in List 2: ");
    scanf("%d", &n2);

    printf("Enter elements of List 2:\n");
    for (int i = 0; i < n2; i++) {
        scanf("%d", &value);
        insertEnd(&list2, value);
    }

    printf("\nList 1: ");
    display(list1);

    printf("List 2: ");
    display(list2);

    list1 = concatenate(list1, list2);

    printf("\nConcatenated List: ");
    display(list1);

    return 0;
}

// Write a program to perform the operations of the Double 
// linked list: - Insertion - Deletion - Display 
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *prev;
    struct Node *next;
};

struct Node *head = NULL;

// Function to create a new node
struct Node* createNode(int value) {
    struct Node *newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = value;
    newNode->prev = NULL;
    newNode->next = NULL;
    return newNode;
}

// Insert at end
void insertEnd(int value) {
    struct Node *newNode = createNode(value);

    if (head == NULL) {
        head = newNode;
        return;
    }

    struct Node *temp = head;
    while (temp->next != NULL)
        temp = temp->next;

    temp->next = newNode;
    newNode->prev = temp;
}

// Delete a node by value
void deleteValue(int value) {
    struct Node *temp = head;

    if (head == NULL) {
        printf("List is empty!\n");
        return;
    }

    while (temp != NULL && temp->data != value)
        temp = temp->next;

    if (temp == NULL) {
        printf("Value not found!\n");
        return;
    }

    if (temp->prev != NULL)
        temp->prev->next = temp->next;
    else
        head = temp->next;  // deleting first node

    if (temp->next != NULL)
        temp->next->prev = temp->prev;

    printf("Deleted: %d\n", value);
    free(temp);
}

// Display list
void display() {
    struct Node *temp = head;

    if (head == NULL) {
        printf("List is empty!\n");
        return;
    }

    printf("Doubly Linked List: ");
    while (temp != NULL) {
        printf("%d <-> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

// Main Menu-driven Program
int main() {
    int choice, value;

    while (1) {
        printf("\n===== DOUBLY LINKED LIST MENU =====\n");
        printf("1. Insert at End\n");
        printf("2. Delete by Value\n");
        printf("3. Display\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value: ");
                scanf("%d", &value);
                insertEnd(value);
                break;

            case 2:
                printf("Enter value to delete: ");
                scanf("%d", &value);
                deleteValue(value);
                break;

            case 3:
                display();
                break;

            case 4:
                exit(0);

            default:
                printf("Invalid choice!\n");
        }
    }
    return 0;
}

// Write a program to perform tree traversal methods
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *left, *right;
};

// Create a new node
struct Node* createNode(int value) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = value;
    newNode->left = newNode->right = NULL;
    return newNode;
}

// Insert into Binary Tree (simple manual insert for demo)
struct Node* insert(struct Node* root, int value) {
    if (root == NULL)
        return createNode(value);

    if (value < root->data)
        root->left = insert(root->left, value);
    else
        root->right = insert(root->right, value);

    return root;
}

// Inorder Traversal (Left, Root, Right)
void inorder(struct Node* root) {
    if (root == NULL) return;
    inorder(root->left);
    printf("%d ", root->data);
    inorder(root->right);
}

// Preorder Traversal (Root, Left, Right)
void preorder(struct Node* root) {
    if (root == NULL) return;
    printf("%d ", root->data);
    preorder(root->left);
    preorder(root->right);
}

// Postorder Traversal (Left, Right, Root)
void postorder(struct Node* root) {
    if (root == NULL) return;
    postorder(root->left);
    postorder(root->right);
    printf("%d ", root->data);
}

int main() {
    struct Node* root = NULL;
    int n, value;

    printf("Enter number of nodes: ");
    scanf("%d", &n);

    printf("Enter values:\n");
    for (int i = 0; i < n; i++) {
        scanf("%d", &value);
        root = insert(root, value);
    }

    printf("\nInorder Traversal: ");
    inorder(root);

    printf("\nPreorder Traversal: ");
    preorder(root);

    printf("\nPostorder Traversal: ");
    postorder(root);

    printf("\n");
    return 0;
}

// Write a program to perform insertion and deletion in the 
// Binary Search Tree.  
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *left, *right;
};

// Create a new node
struct Node* createNode(int value) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = value;
    newNode->left = newNode->right = NULL;
    return newNode;
}

// Insert in BST
struct Node* insert(struct Node* root, int value) {
    if (root == NULL)
        return createNode(value);

    if (value < root->data)
        root->left = insert(root->left, value);
    else if (value > root->data)
        root->right = insert(root->right, value);

    return root;
}

// Find minimum value node (used in deletion)
struct Node* findMin(struct Node* root) {
    while (root->left != NULL)
        root = root->left;
    return root;
}

// Delete from BST
struct Node* deleteNode(struct Node* root, int value) {
    if (root == NULL)
        return root;

    // Search node
    if (value < root->data)
        root->left = deleteNode(root->left, value);

    else if (value > root->data)
        root->right = deleteNode(root->right, value);

    else {  
        // Node found

        // Case 1: No child
        if (root->left == NULL && root->right == NULL) {
            free(root);
            return NULL;
        }

        // Case 2: One child
        else if (root->left == NULL) {
            struct Node* temp = root->right;
            free(root);
            return temp;
        }
        else if (root->right == NULL) {
            struct Node* temp = root->left;
            free(root);
            return temp;
        }

        // Case 3: Two children
        struct Node* temp = findMin(root->right);
        root->data = temp->data;
        root->right = deleteNode(root->right, temp->data);
    }

    return root;
}

// Inorder Traversal
void inorder(struct Node* root) {
    if (root == NULL) return;
    inorder(root->left);
    printf("%d ", root->data);
    inorder(root->right);
}

int main() {
    struct Node* root = NULL;
    int choice, value;

    while (1) {
        printf("\n====== Binary Search Tree Menu ======\n");
        printf("1. Insert\n");
        printf("2. Delete\n");
        printf("3. Display (Inorder)\n");
        printf("4. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value to insert: ");
                scanf("%d", &value);
                root = insert(root, value);
                break;

            case 2:
                printf("Enter value to delete: ");
                scanf("%d", &value);
                root = deleteNode(root, value);
                break;

            case 3:
                printf("Inorder Traversal: ");
                inorder(root);
                printf("\n");
                break;

            case 4:
                exit(0);

            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}

// Write a program to represent an undirected graph using the 
// adjacency matrix to implement the graph and perform the  
// operations with menu-driven options for the following tasks:  
// 1. Create graph 2. Insert an edge 3. Print Adjacency Matrix 
// 4. List all vertices that are adjacent to a specified vertex. 6. 
// Exit program 
#include <stdio.h>

#define MAX 20

int adj[MAX][MAX];
int n = 0;   // number of vertices

// Function to create graph
void createGraph() {
    int i, j, edges, src, dest;

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    // Initialize all to 0
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            adj[i][j] = 0;

    printf("Enter number of edges: ");
    scanf("%d", &edges);

    printf("Enter edges (src dest):\n");
    for (i = 0; i < edges; i++) {
        scanf("%d %d", &src, &dest);
        if (src >= 0 && src < n && dest >= 0 && dest < n) {
            adj[src][dest] = 1;
            adj[dest][src] = 1; // Undirected graph
        } else {
            printf("Invalid edge!\n");
            i--;
        }
    }
    printf("Graph created successfully!\n");
}

// Insert an edge
void insertEdge() {
    int src, dest;

    printf("Enter edge to insert (src dest): ");
    scanf("%d %d", &src, &dest);

    if (src >= 0 && src < n && dest >= 0 && dest < n) {
        adj[src][dest] = 1;
        adj[dest][src] = 1;
        printf("Edge inserted successfully.\n");
    } else {
        printf("Invalid vertices! Edge not inserted.\n");
    }
}

// Print adjacency matrix
void printAdjMatrix() {
    int i, j;

    printf("\nAdjacency Matrix:\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++)
            printf("%d ", adj[i][j]);
        printf("\n");
    }
}

// List adjacent vertices
void displayAdjacent() {
    int v, i;

    printf("Enter vertex to display adjacent vertices: ");
    scanf("%d", &v);

    if (v < 0 || v >= n) {
        printf("Invalid vertex!\n");
        return;
    }

    printf("Vertices adjacent to %d: ", v);
    for (i = 0; i < n; i++) {
        if (adj[v][i] == 1)
            printf("%d ", i);
    }
    printf("\n");
}

int main() {
    int choice;

    while (1) {
        printf("\n------ MENU ------\n");
        printf("1. Create Graph\n");
        printf("2. Insert an Edge\n");
        printf("3. Print Adjacency Matrix\n");
        printf("4. Display Adjacent Vertices of a Vertex\n");
        printf("5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: createGraph(); break;
            case 2: insertEdge(); break;
            case 3: printAdjMatrix(); break;
            case 4: displayAdjacent(); break;
            case 5: return 0;
            default: printf("Invalid choice! Try again.\n");
        }
    }
}
