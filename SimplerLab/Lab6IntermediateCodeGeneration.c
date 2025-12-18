/* lab6_intermediate_code.c */
#include <stdio.h>
#include <string.h>

// A very simple hardcoded generator for x = a + b * c logic
// In a real compiler, this uses a parser tree traversal.

int temp_count = 1;

void gen(char op, char arg1[], char arg2[], char result[]) {
    sprintf(result, "t%d", temp_count++);
    printf("%s = %s %c %s\n", result, arg1, op, arg2);
}

int main() {
    char str[100] = "x=a+b*c"; 
    // Hardcoded logic for a + b * c to demonstrate 3AC generation
    // Step 1: Handle *
    // Step 2: Handle +
    // Step 3: Assignment
    
    printf("Input: %s\n", str);
    printf("Three Address Code:\n");

    char t1[5], t2[5];
    
    // Simulating the parse of b * c
    gen('*', "b", "c", t1); // t1 = b * c

    gen('+', "a", t1, t2);

    // Assignment
    printf("x = %s\n", t2);

    return 0;
}