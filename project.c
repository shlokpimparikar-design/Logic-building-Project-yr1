#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Item {
    int id;
    char name[30];
    int quantity;
    float price;
};

void addItem();
void displayItems();
void searchItem();
void editItem();
void deleteItem();
void exitProgram();

int main() {
    int choice;
    while(1) {
        printf("\n========================================\n");
        printf("      INVENTORY CONTROL SYSTEM\n");
        printf("========================================\n");
        printf("1. Add New Item\n2. Display Items\n3. Search Item\n4. Edit Item\n5. Delete Item\n6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch(choice) {
            case 1: addItem(); break;
            case 2: displayItems(); break;
            case 3: searchItem(); break;
            case 4: editItem(); break;
            case 5: deleteItem(); break;
            case 6: exitProgram(); break;
            default: printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}

void addItem() {
    FILE *fp = fopen("inventory.dat", "ab");
    struct Item item;
    if(fp == NULL) { printf("Error opening file!\n"); return; }
    printf("Enter Item ID: ");
    scanf("%d", &item.id);
    printf("Enter Item Name: ");
    scanf("%s", item.name);
    printf("Enter Quantity: ");
    scanf("%d", &item.quantity);
    printf("Enter Price: ");
    scanf("%f", &item.price);
    fwrite(&item, sizeof(struct Item), 1, fp);
    fclose(fp);
    printf("Item added successfully!\n");
}

void displayItems() {
    FILE *fp = fopen("inventory.dat", "rb");
    struct Item item;
    if(fp == NULL) { printf("Error opening file!\n"); return; }
    printf("\nID\tName\t\tQuantity\tPrice\n");
    printf("--------------------------------------------------\n");
    while(fread(&item, sizeof(struct Item), 1, fp)) {
        printf("%d\t%s\t\t%d\t\t%.2f\n", item.id, item.name, item.quantity, item.price);
    }
    fclose(fp);
}

void searchItem() {
    FILE *fp = fopen("inventory.dat", "rb");
    struct Item item;
    int id, found = 0;
    if(fp == NULL) { printf("Error opening file!\n"); return; }
    printf("Enter Item ID to search: ");
    scanf("%d", &id);
    while(fread(&item, sizeof(struct Item), 1, fp)) {
        if(item.id == id) {
            printf("\nID: %d\nName: %s\nQuantity: %d\nPrice: %.2f\n", item.id, item.name, item.quantity, item.price);
            found = 1;
            break;
        }
    }
    if(!found) { printf("Item not found!\n"); }
    fclose(fp);
}

void editItem() {
    FILE *fp = fopen("inventory.dat", "r+b");
    struct Item item;
    int id, found = 0;
    if(fp == NULL) { printf("Error opening file!\n"); return; }
    printf("Enter Item ID to edit: ");
    scanf("%d", &id);
    while(fread(&item, sizeof(struct Item), 1, fp)) {
        if(item.id == id) {
            printf("Enter new name: ");
            scanf("%s", item.name);
            printf("Enter new quantity: ");
            scanf("%d", &item.quantity);
            printf("Enter new price: ");
            scanf("%f", &item.price);
            fseek(fp, -sizeof(struct Item), SEEK_CUR);
            fwrite(&item, sizeof(struct Item), 1, fp);
            found = 1;
            break;
        }
    }
    if(!found) { printf("Item not found!\n"); }
    else { printf("Item updated successfully!\n"); }
    fclose(fp);
}

void deleteItem() {
    FILE *fp = fopen("inventory.dat", "rb");
    FILE *temp = fopen("temp.dat", "wb");
    struct Item item;
    int id, found = 0;
    if(fp == NULL || temp == NULL) { printf("Error opening file!\n"); return; }
    printf("Enter Item ID to delete: ");
    scanf("%d", &id);
    while(fread(&item, sizeof(struct Item), 1, fp)) {
        if(item.id != id) {
            fwrite(&item, sizeof(struct Item), 1, temp);
        } else {
            found = 1;
        }
    }
    fclose(fp);
    fclose(temp);
    remove("inventory.dat");
    rename("temp.dat", "inventory.dat");
    if(found) { printf("Item deleted successfully!\n"); }
    else { printf("Item not found!\n"); }
}

void exitProgram() {
    printf("Exiting program...\n");
    exit(0);
}

