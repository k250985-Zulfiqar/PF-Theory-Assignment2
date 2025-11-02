#include <stdio.h>

void push(int stack[], int *top, int size);
void pop(int stack[], int *top);
void peek(int stack[], int top);
void display(int stack[], int top);

int main() {
    int stack[10];
    int top = -1;
    int size = 10;
    int x;
    printf("Stack Management System\n");

    while(1){
        printf("\n1. PUSH");
        printf("\n2. POP");
        printf("\n3. PEEK");
        printf("\n4. DISPLAY");
        printf("\n5. EXIT");
        printf("\nEnter your choice: ");
        scanf("%d", &x);

        switch (x) {
            case 1:
                push(stack, &top, size);
                break;
            case 2:
                pop(stack, &top);
                break;
            case 3:
                peek(stack, top);
                break;
            case 4:
                display(stack, top);
                break;
            case 5:
                printf("Program closed!!!\n");
                return 0;
            default:
                printf("Invalid option.\n");
        }
    }
}

void push(int stack[], int *top, int size) {
    int value;
    if (*top == size - 1)
        printf("Stack overflow.\n");
    else {
        printf("Enter value to push: ");
        scanf("%d", &value);
        *top = *top + 1;
        stack[*top] = value;
        printf("%d added to stack.\n", value);
    }
}

void pop(int stack[], int *top) {
    if (*top == -1)
        printf("Stack underflow.\n");
    else {
        printf("%d removed from stack.\n", stack[*top]);
        *top = *top - 1;
    }
}

void peek(int stack[], int top) {
    if (top == -1)
        printf("Stack is empty.\n");
    else
        printf("Top element: %d\n", stack[top]);
}

void display(int stack[], int top) {
    int i;
    if (top == -1)
        printf("Stack is empty.\n");
    else {
        printf("Stack elements:\n");
        for (i = top; i >= 0; i--)
            printf("%d\n", stack[i]);
    }
}

