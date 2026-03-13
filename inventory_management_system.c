#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "inventory.dat"
#define LOW_STOCK_LIMIT 5

struct Item {
    int id;
    char name[50];
    int quantity;
    float price;
};

/* Function declarations */
void addItem();
void displayItems();
void updateStock();
void searchItem();
void lowStockAlert();

int main() {
    int choice;

    do {
        printf("\n===== Inventory Management System =====\n");
        printf("1. Add Item\n");
        printf("2. Display All Items\n");
        printf("3. Update Stock\n");
        printf("4. Search Item\n");
        printf("5. Low Stock Alert\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: addItem(); break;
            case 2: displayItems(); break;
            case 3: updateStock(); break;
            case 4: searchItem(); break;
            case 5: lowStockAlert(); break;
            case 0: printf("Exiting program...\n"); break;
            default: printf("Invalid choice!\n");
        }
    } while(choice != 0);

    return 0;
}

/* Add item to inventory */
void addItem() {
    FILE *fp;
    struct Item item;

    fp = fopen(FILE_NAME, "ab");
    if(fp == NULL) {
        printf("File error!\n");
        return;
    }

    printf("Enter Item ID: ");
    scanf("%d", &item.id);
    printf("Enter Item Name: ");
    scanf(" %[^\n]", item.name);
    printf("Enter Quantity: ");
    scanf("%d", &item.quantity);
    printf("Enter Price: ");
    scanf("%f", &item.price);

    fwrite(&item, sizeof(item), 1, fp);
    fclose(fp);

    printf("Item added successfully!\n");
}

/* Display all items */
void displayItems() {
    FILE *fp;
    struct Item item;

    fp = fopen(FILE_NAME, "rb");
    if(fp == NULL) {
        printf("No records found!\n");
        return;
    }

    printf("\nID\tName\t\tQuantity\tPrice\n");
    printf("--------------------------------------------\n");

    while(fread(&item, sizeof(item), 1, fp)) {
        printf("%d\t%s\t\t%d\t\t%.2f\n",
               item.id, item.name, item.quantity, item.price);
    }

    fclose(fp);
}

/* Update stock quantity */
void updateStock() {
    FILE *fp;
    struct Item item;
    int id, found = 0;
    int newQty;

    fp = fopen(FILE_NAME, "rb+");
    if(fp == NULL) {
        printf("File error!\n");
        return;
    }

    printf("Enter Item ID to update: ");
    scanf("%d", &id);

    while(fread(&item, sizeof(item), 1, fp)) {
        if(item.id == id) {
            printf("Enter new quantity: ");
            scanf("%d", &newQty);
            item.quantity = newQty;

            fseek(fp, -sizeof(item), SEEK_CUR);
            fwrite(&item, sizeof(item), 1, fp);

            found = 1;
            printf("Stock updated successfully!\n");
            break;
        }
    }

    if(!found)
        printf("Item not found!\n");

    fclose(fp);
}

/* Search item by ID */
void searchItem() {
    FILE *fp;
    struct Item item;
    int id, found = 0;

    fp = fopen(FILE_NAME, "rb");
    if(fp == NULL) {
        printf("File error!\n");
        return;
    }

    printf("Enter Item ID to search: ");
    scanf("%d", &id);

    while(fread(&item, sizeof(item), 1, fp)) {
        if(item.id == id) {
            printf("\nItem Found:\n");
            printf("ID: %d\n", item.id);
            printf("Name: %s\n", item.name);
            printf("Quantity: %d\n", item.quantity);
            printf("Price: %.2f\n", item.price);
            found = 1;
            break;
        }
    }

    if(!found)
        printf("Item not found!\n");

    fclose(fp);
}

/* Low stock alert */
void lowStockAlert() {
    FILE *fp;
    struct Item item;
    int found = 0;

    fp = fopen(FILE_NAME, "rb");
    if(fp == NULL) {
        printf("File error!\n");
        return;
    }

    printf("\nLow Stock Items (Quantity <= %d):\n", LOW_STOCK_LIMIT);
    printf("ID\tName\t\tQuantity\n");
    printf("--------------------------------\n");

    while(fread(&item, sizeof(item), 1, fp)) {
        if(item.quantity <= LOW_STOCK_LIMIT) {
            printf("%d\t%s\t\t%d\n",
                   item.id, item.name, item.quantity);
            found = 1;
        }
    }

    if(!found)
        printf("No low stock items.\n");

    fclose(fp);
}