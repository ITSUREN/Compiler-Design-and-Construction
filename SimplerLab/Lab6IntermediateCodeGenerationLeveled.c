/* lab6_intermediate_code_gen.c */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Global counter for temporary variables (t1, t2, ...)
int temp_count = 1;

// Function to return precedence of operators
int precedence(char op) {
    if (op == '*' || op == '/') return 2;
    if (op == '+' || op == '-') return 1;
    return 0;
}

// Helper to generate a new temporary variable name
void newTemp(char *buffer) {
    sprintf(buffer, "t%d", temp_count++);
}

// Step 1: Convert Infix (A+B) to Postfix (AB+) to handle precedence
void infixToPostfix(char *infix, char *postfix) {
    char stack[100];
    int top = -1, k = 0;

    for (int i = 0; infix[i] != '\0'; i++) {
        char ch = infix[i];

        // Skip whitespace
        if (ch == ' ' || ch == '\t') continue;

        // If operand, add to output
        if (isalnum(ch)) {
            postfix[k++] = ch;
        }
        else if (ch == '(') {
            stack[++top] = ch;
        }
        else if (ch == ')') {
            while (top != -1 && stack[top] != '(') {
                postfix[k++] = stack[top--];
            }
            top--; // Pop '('
        }
        else { // Operator
            while (top != -1 && precedence(stack[top]) >= precedence(ch)) {
                postfix[k++] = stack[top--];
            }
            stack[++top] = ch;
        }
    }
    // Pop remaining operators
    while (top != -1) {
        postfix[k++] = stack[top--];
    }
    postfix[k] = '\0';
}

// Step 2: Generate 3AC from Postfix string
void generate3AC(char *postfix) {
    char stack[50][10]; // Stack to hold operand names (e.g., "a", "t1")
    int top = -1;

    for (int i = 0; postfix[i] != '\0'; i++) {
        char ch = postfix[i];
        
        // If operand, push to stack as a string
        if (isalnum(ch)) {
            char operand[2] = {ch, '\0'};
            strcpy(stack[++top], operand);
        }
        // If operator, pop two operands and generate code
        else {
            char op2[10], op1[10], temp[10];
            strcpy(op2, stack[top--]);
            strcpy(op1, stack[top--]);
            
            newTemp(temp); // Get new temp variable (e.g., t1)
            
            // Print the 3AC instruction
            printf("%s = %s %c %s\n", temp, op1, ch, op2);
            
            // Push the result (temp var) back to stack
            strcpy(stack[++top], temp);
        }
    }
    // The final element in stack is the result of the RHS
    printf("Result stored in: %s\n", stack[top]);
}

int main() {
    char input[100], lhs[10], rhs[100], postfix[100];
    
    printf("Enter Expression (e.g., x=a+b*c): ");
    scanf("%s", input);

    // Split input into LHS (result) and RHS (expression)
    // We assume the format "variable=expression"
    char *token = strtok(input, "=");
    strcpy(lhs, token);
    token = strtok(NULL, "=");
    if(token) strcpy(rhs, token);

    printf("\n--- Three Address Code ---\n");
    
    // 1. Convert RHS to Postfix
    infixToPostfix(rhs, postfix);
    
    // 2. Evaluate Postfix to generate 3AC
    generate3AC(postfix);
    
    // 3. Final assignment
    // The generate3AC function prints the computation. 
    // We assume the last temp generated (tX) holds the value.
    // Note: To match the exact tX, we'd peek the stack in generate3AC, 
    // but for simplicity, we just print the final assignment here.
    printf("%s = t%d\n", lhs, temp_count - 1);

    return 0;
}