#include <stdio.h>
#include <string.h>

void getCustomerInfo(char name[], char cnic[]) {
    printf("Enter Customer Name: ");
    scanf(" %[^\n]", name);
    printf("Enter Customer CNIC: ");
    scanf(" %[^\n]", cnic);
}

void displayInventory(int codes[], int stock[], float price[], int count) {
    int i;
    printf("\n       Available Inventory\n\n");
    for (i = 0; i < count; i++) {
        printf("Product Code: %d | Quantity: %d | Price: %.2f\n", codes[i], stock[i], price[i]);
    }
}

void updateInventory(int codes[], int stock[], int count, int code, int qty) {
    int i;
    for (i = 0; i < count; i++) {
        if (codes[i] == code) {
            if (stock[i] >= qty) {
                stock[i] = stock[i] - qty;
            } else {
                printf("Not enough stock available.\n\n");
            }
            return;
        }
    }
    printf("Product code not found.\n\n");
}

float addToCart(int codes[], int stock[], float price[], int count) {
    int code, qty, i;
    float total = 0;

    while (1) {
        printf("\nEnter Product Code to Add (0 to stop): ");
        scanf("%d", &code);
        if (code == 0)
            break;

        printf("Enter Quantity: ");
        scanf("%d", &qty);

        for (i = 0; i < count; i++) {
            if (codes[i] == code) {
                if (stock[i] >= qty) {
                    total = total + (price[i] * qty);
                    updateInventory(codes, stock, count, code, qty);
                } else {
                    printf("Not enough stock.\n\n");
                }
                break;
            }
        }

        if (i == count) {
            printf("Invalid product code.\n\n");
        }
    }

    return total;
}

float applyPromo(float total) {
    char promo[20];
    char validPromo[] = "Eid2025";

    printf("Do you have a promo code? (Enter or type 'no'): ");
    scanf(" %s", promo);

    if (strcmp(promo, validPromo) == 0) {
        printf("Promo code applied! 25%% discount granted.\n\n");
        total = total * 0.75;
    } else if (strcmp(promo, "no") != 0) {
        printf("Invalid promo code.\n\n");
    }

    return total;
}

void showInvoice(char name[], char cnic[], float total, float discounted) {
    printf("\n          Customer Invoice\n\n");
    printf("Name: %s\n", name);
    printf("CNIC: %s\n", cnic);
    printf("Total Bill (without discount): %.2f\n", total);
    printf("Final Bill (after discount): %.2f\n", discounted);
    printf("------------------------------------\n\n");
}

int main() {
    int codes[4] = {1, 2, 3, 4};
    int stock[4] = {50, 10, 20, 8};
    float price[4] = {100, 200, 300, 150};
    int count = 4;
    int choice;
    float total = 0;
    float finalBill = 0;
    char name[50];
    char cnic[20];

    do {
        printf("\n       Supermarket Inventory Menu \n\n");
        printf("1. Enter Customer Information\n");
        printf("2. Display Inventory\n");
        printf("3. Add Items to Cart\n");
        printf("4. Display Bill\n");
        printf("5. Show Invoice\n");
        printf("6. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            getCustomerInfo(name, cnic);
        } else if (choice == 2) {
            displayInventory(codes, stock, price, count);
        } else if (choice == 3) {
            total = addToCart(codes, stock, price, count);
            finalBill = applyPromo(total);
        } else if (choice == 4) {
            printf("Total Bill (without discount): %.2f\n", total);
            printf("Final Bill (after discount): %.2f\n", finalBill);
        } else if (choice == 5) {
            showInvoice(name, cnic, total, finalBill);
        } else if (choice == 6) {
            printf("Exiting system.\n\n");
        } else {
            printf("Invalid option.\n\n");
        }
    } while(choice!=6);

    return 0;
}

