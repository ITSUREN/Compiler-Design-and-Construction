/* lab3_recursive_descent.c */
#include <stdio.h>
#include <stdlib.h>

char *input;
int i = 0;

void A() {
    if (input[i] == 'a') {
        i++; // Match 'a'
    } 
    // If not 'a', assume epsilon (do nothing)
}

void S() {
    if (input[i] == 'a') {
        i++;
        A();
        if (input[i] == 'b') {
            i++;
            // Check if string ended
            if (input[i] == '\0') 
                printf("String Accepted\n");
            else 
                printf("String Rejected (extra chars)\n");
        } else {
            printf("String Rejected (missing b)\n");
        }
    } else {
        printf("String Rejected (missing starting a)\n");
    }
}

int main() {
    char str[100];
    printf("Enter string: ");
    scanf("%s", str);
    input = str;
    S();
    return 0;
}