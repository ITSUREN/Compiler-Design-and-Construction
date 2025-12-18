/* lab7_target_code_gen.c */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void generateAssembly(char *line) {
    char result[10], eq[5], arg1[10], op[5], arg2[10];
    int count;

    // Try to parse: result = arg1 op arg2 (e.g., t1 = a + b)
    // We expect 5 strings separated by spaces
    count = sscanf(line, "%s %s %s %s %s", result, eq, arg1, op, arg2);

    if (count == 5) {
        // Binary Operation detected
        printf("\tMOV R0, %s\n", arg1);
        
        if (strcmp(op, "+") == 0)      printf("\tADD R0, %s\n", arg2);
        else if (strcmp(op, "-") == 0) printf("\tSUB R0, %s\n", arg2);
        else if (strcmp(op, "*") == 0) printf("\tMUL R0, %s\n", arg2);
        else if (strcmp(op, "/") == 0) printf("\tDIV R0, %s\n", arg2);
        
        printf("\tMOV %s, R0\n", result);
    } 
    else if (count == 3) {
        // Assignment detected (e.g., x = t1)
        // sscanf matched 3 items: result, =, arg1
        printf("\tMOV R0, %s\n", arg1);
        printf("\tMOV %s, R0\n", result);
    } 
    else {
        // Format was not recognized
        printf("Error: Could not parse line. \n");
        printf("Expected format: 't1 = a + b' (spaces required!)\n");
    }
}

int main() {
    char line[100];

    printf("--- Target Code Generator ---\n");
    printf("Enter 3AC line by line (spaces are mandatory).\n");
    printf("Examples:\n  t1 = a + b\n  x = t1\n");
    printf("Type 'exit' to finish.\n\n");

    while (1) {
        printf("Input: ");
        
        // Read line
        if (fgets(line, sizeof(line), stdin) == NULL) break;
        
        // Remove newline at the end
        line[strcspn(line, "\n")] = 0;

        // Check for empty line or exit
        if (strlen(line) == 0) continue;
        if (strcmp(line, "exit") == 0) break;

        printf("Assembly:\n");
        generateAssembly(line);
        printf("\n");
    }

    return 0;
}