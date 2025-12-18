/* lab7_target_code.c */
#include <stdio.h>
#include <string.h>

int main() {
    // Input 3AC is assumed to be in a file or fixed array
    // Example: t1 = a + b
    
    char op[5], arg1[10], arg2[10], result[10];

    FILE *fp = fopen("icg_input.txt", "r");
    if(!fp) { printf("Error\n"); return 1; }

    printf("Target Code (Assembly):\n");
    
    while(fscanf(fp, "%s %s %s %s", op, arg1, arg2, result) != EOF) {
        if(strcmp(op, "+") == 0) {
            printf("MOV R0, %s\n", arg1);
            printf("ADD R0, %s\n", arg2);
            printf("MOV %s, R0\n", result);
        }
        else if(strcmp(op, "*") == 0) {
            printf("MOV R0, %s\n", arg1);
            printf("MUL R0, %s\n", arg2);
            printf("MOV %s, R0\n", result);
        }
        else if(strcmp(op, "=") == 0) {
            printf("MOV R0, %s\n", arg1);
            printf("MOV %s, R0\n", result);
        }
    }
    
    fclose(fp);
    return 0;
}