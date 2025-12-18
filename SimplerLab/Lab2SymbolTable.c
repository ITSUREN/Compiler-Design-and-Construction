/* lab2_symbol_table.c */
#include <stdio.h>
#include <string.h>

struct Symbol {
    char name[20];
    char type[20];
    char scope[20];
};

struct Symbol table[100];
int count = 0;

void insert() {
    if(count >= 100) { printf("Table Full\n"); return; }
    printf("Enter Name, Type, Scope: ");
    scanf("%s %s %s", table[count].name, table[count].type, table[count].scope);
    count++;
    printf("Inserted successfully.\n");
}

void lookup() {
    char searchName[20];
    printf("Enter name to search: ");
    scanf("%s", searchName);
    for(int i=0; i<count; i++) {
        if(strcmp(table[i].name, searchName) == 0) {
            printf("Found: %s \t %s \t %s\n", table[i].name, table[i].type, table[i].scope);
            return;
        }
    }
    printf("Not Found.\n");
}

void display() {
    printf("\nName \t Type \t Scope\n");
    for(int i=0; i<count; i++) {
        printf("%s \t %s \t %s\n", table[i].name, table[i].type, table[i].scope);
    }
}

int main() {
    int choice;
    do {
        printf("\n1. Insert 2. Lookup 3. Display 4. Exit\nChoice: ");
        scanf("%d", &choice);
        switch(choice) {
            case 1: insert(); break;
            case 2: lookup(); break;
            case 3: display(); break;
        }
    } while(choice != 4);
    return 0;
}