/* lab1_lexical_analyzer.c */
#include <stdio.h>
#include <ctype.h>
#include <string.h>

int isKeyword(char buffer[]) {
    char keywords[32][10] = {"auto","break","case","char","const","continue","default",
                            "do","double","else","enum","extern","float","for","goto",
                            "if","int","long","register","return","short","signed",
                            "sizeof","static","struct","switch","typedef","union",
                            "unsigned","void","volatile","while"};
    for(int i = 0; i < 32; ++i){
        if(strcmp(keywords[i], buffer) == 0) return 1;
    }
    return 0;
}

int main() {
    char ch, buffer[15], operators[] = "+-*/%=";
    FILE *fp;
    int i, j = 0;

    fp = fopen("input.txt","r");
    if(fp == NULL) { printf("Error opening file\n"); return 0; }

    printf("Token \t\t Type\n");
    printf("------------------------\n");

    while((ch = fgetc(fp)) != EOF) {
        // Check Operators
        for(i = 0; i < 6; ++i) {
            if(ch == operators[i])
                printf("%c \t\t Operator\n", ch);
        }

        // Check Alphanumeric (Identifier or Keyword)
        if(isalnum(ch)) {
            buffer[j++] = ch;
        } else if((ch == ' ' || ch == '\n' || ch == ';' || ch == ',') && (j != 0)) {
            buffer[j] = '\0';
            j = 0;
            if(isKeyword(buffer))
                printf("%s \t\t Keyword\n", buffer);
            else if(isdigit(buffer[0])) // Simple check for constant
                printf("%s \t\t Constant\n", buffer);
            else
                printf("%s \t\t Identifier\n", buffer);
        }
        
        // Simple String/Comment handling could be added here
        // For brevity, semi-colons are treated as delimiters
    }
    fclose(fp);
    return 0;
}