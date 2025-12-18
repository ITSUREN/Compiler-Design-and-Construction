/* lab4_shift_reduce.c */
#include <stdio.h>
#include <string.h>

char stack[50], input[50];
int top = -1;

void push(char ch) { stack[++top] = ch; stack[top+1] = '\0'; }
void pop(int n) { top -= n; stack[top+1] = '\0'; }

void printStatus(char *action) {
    printf("%-10s \t %-10s \t %s\n", stack, input, action);
}

void check() {
    // Check for handles in stack (simple string matching)
    // Grammar: E->E+E, E->E*E, E->(E), E->a
    // We prioritize * over + by checking length/context if needed, 
    // but here we do simple right-most reduction simulation
    
    // Check for 'a' -> 'E'
    if(top >= 0 && stack[top] == 'a') {
        stack[top] = 'E';
        printStatus("Reduce E->a");
        check(); // Re-check after reduction
    }
    // Check for E*E -> E
    else if(top >= 2 && stack[top] == 'E' && stack[top-1] == '*' && stack[top-2] == 'E') {
        pop(2); // Remove *E, leave first E
        printStatus("Reduce E->E*E");
        check();
    }
    // Check for E+E -> E
    else if(top >= 2 && stack[top] == 'E' && stack[top-1] == '+' && stack[top-2] == 'E') {
        pop(2);
        printStatus("Reduce E->E+E");
        check();
    }
    // Check for (E) -> E
    else if(top >= 2 && stack[top] == ')' && stack[top-1] == 'E' && stack[top-2] == '(') {
        pop(2);
        stack[top] = 'E'; // Replace '(' with 'E'
        printStatus("Reduce E->(E)");
        check();
    }
}

int main() {
    printf("Grammar: E->E+E | E*E | (E) | a\n");
    printf("Enter input string: ");
    scanf("%s", input);

    printf("Stack \t\t Input \t\t Action\n");
    int len = strlen(input);
    
    for(int i = 0; i < len; i++) {
        push(input[i]);
        input[i] = ' '; // mark as consumed (visual only)
        printStatus("Shift");
        check();
    }

    if(top == 0 && stack[top] == 'E')
        printf("ACCEPTED\n");
    else
        printf("REJECTED\n");

    return 0;
}