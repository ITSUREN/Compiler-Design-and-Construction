/* lab5_closure.c */
#include <stdio.h>
#include <string.h>

// Productions
char productions[3][5] = {"S->AB", "A->a", "B->b"};
int num_prods = 3;

void closure(char *state) {
    printf("Closure(%s) = {\n", state);
    printf("  %s\n", state); // The item itself

    // Find the symbol after '.'
    char *dot = strchr(state, '.');
    if (dot != NULL && *(dot+1) != '\0') {
        char nextSymbol = *(dot+1);
        
        // If next symbol is Non-Terminal (uppercase), add its productions
        if(nextSymbol >= 'A' && nextSymbol <= 'Z') {
            for(int i=0; i<num_prods; i++) {
                if(productions[i][0] == nextSymbol) {
                    // Add dot at the beginning of RHS
                    printf("  %c->.%s\n", productions[i][0], productions[i]+2);
                }
            }
        }
    }
    printf("}\n");
}

int main() {
    // Initial item for S -> AB is S -> .AB
    // Represented string: "S->.AB"
    printf("Grammar:\n S->AB\n A->a\n B->b\n\n");
    
    char item[] = "S->.AB";
    closure(item);
    
    return 0;
}