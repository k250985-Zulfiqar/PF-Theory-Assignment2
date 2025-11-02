#include <stdio.h>
#include <string.h>

void addBook(int isbns[], char titles[][50], float prices[], int quantities[], int *count, int maxBooks) {
    int isbn, i;
    if (*count>=maxBooks) {
        printf("Inventory is full.\n");
        return;
    }

    printf("Enter ISBN: ");
    scanf("%d",&isbn);

    for (i=0; i < *count; i++) {
        if (isbns[i] == isbn) {
            printf("Duplicate ISBN. Cannot add!!!\n");
            return;
        }
    }

    isbns[*count] = isbn;

    printf("Enter Book Title: ");
    scanf(" %[^\n]", titles[*count]);

    printf("Enter Price: ");
    scanf("%f", &prices[*count]);

    printf("Enter Quantity: ");
    scanf("%d", &quantities[*count]);

    (*count)++;
    printf("Book added successfully!!!\n");
}

void processSale(int isbns[], int quantities[], int count) {
    int isbn, qty, i;
    if (count == 0) {
        printf("No books in inventory!!!\n");
        return;
    }

    printf("Enter ISBN to sell: ");
    scanf("%d", &isbn);

    for (i = 0; i < count; i++) {
        if (isbns[i] == isbn) {
            printf("Enter Quantity Sold: ");
            scanf("%d", &qty);
            if (quantities[i] < qty) {
                printf("Insufficient stock available!!!\n");
                return;
            }
            quantities[i] -= qty;
            printf("Sale processed successfully!!!\n");
            return;
        }
    }

    printf("Book not found.\n");
}

void lowStockReport(int isbns[], char titles[][50], float prices[], int quantities[], int count) {
    int found = 0;
    int i;
    printf("\n       Low Stock Books (Quantity < 5)\n");
    for (i = 0; i < count; i++) {
        if (quantities[i] < 5) {
            printf("ISBN: %d | Title: %s | Price: %.2f | Quantity: %d\n", 
                   isbns[i], titles[i], prices[i], quantities[i]);
            found = 1;
        }
    }
    if (!found) {
        printf("No books are low on stock.\n");
    }
}

int main() {
    int isbns[100];
    char titles[100][50];
    float prices[100];
    int quantities[100];
    int count = 0;
    int choice;
    int maxBooks = 100;

    do {
        printf("\n      Liberty Books Inventory\n\n");
        printf("1) Add New Book\n");
        printf("2) Process a Sale\n");
        printf("3) Generate Low Stock Report\n");
        printf("4) Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice){
            case 1:
                addBook(isbns, titles, prices, quantities, &count, maxBooks);
                break;
            case 2:
                processSale(isbns, quantities, count);
                break;
            case 3:
                lowStockReport(isbns, titles, prices, quantities, count);
                break;
            case 4:
                printf("Exiting program.\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    }while(choice!=4);
    return 0;
}

