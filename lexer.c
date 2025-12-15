#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "compiler.h"

#define N 4096 
#define EOF_MARKER EOF 

char buffer[2 * N];
char *lexemeBegin, *forward;
FILE *sourceFile;
int lineNo = 1;

// --- Buffer Logic (Same as before) ---
int reloadBuffer(int half) {
    int start = (half == 0) ? 0 : N;
    size_t count = fread(&buffer[start], 1, N, sourceFile);
    if (count < N) buffer[start + count] = EOF_MARKER;
    return count;
}

void initLexer(const char *filename) {
    sourceFile = fopen(filename, "r");
    if (!sourceFile) { perror("File Error"); exit(1); }
    forward = buffer; lexemeBegin = buffer;
    reloadBuffer(0); reloadBuffer(1);
    
    initSymbolTable(); // Initialize our "DB"
}

char* extractLexeme() {
    int len = forward - lexemeBegin; // simplified for example
    if (len <= 0) return strdup("");
    char *str = (char*)malloc(len + 1);
    strncpy(str, lexemeBegin, len);
    str[len] = '\0';
    return str;
}

int isKeyword(const char *str) {
    const char *keywords[] = {"if", "else", "while", "int", "return", NULL};
    for (int i = 0; keywords[i]; i++) if (strcmp(str, keywords[i]) == 0) return 1;
    return 0;
}

// --- Main Lexer Loop ---
Token getNextToken() {
    Token token;
    token.entry = NULL;
    int state = 0;
    
    while (1) {
        char c = *forward++;
        
        // --- Sentinel Handling (Abbreviated for clarity, see previous for full) ---
        if (c == EOF_MARKER) {
            if (forward == &buffer[N]) { reloadBuffer(1); c = *forward; if(c==EOF) goto ret_eof; forward++; }
            else if (forward == &buffer[2*N]) { reloadBuffer(0); forward = buffer; c = *forward; if(c==EOF) goto ret_eof; forward++; }
            else { goto ret_eof; }
        }

        switch (state) {
            case 0:
                if (isspace(c)) {
                    if (c == '\n') lineNo++;
                    lexemeBegin = forward; continue;
                }
                if (isalpha(c)) state = 1;
                else if (isdigit(c)) state = 2;
                else {
                    token.line = lineNo;
                    lexemeBegin = forward - 1;
                    token.lexeme = extractLexeme();
                    token.type = TOK_OP; // Simplified grouping
                    // Specific checks
                    if(c==';') token.type = TOK_SEMI;
                    return token;
                }
                break;

            case 1: // ID or Keyword
                if (!isalnum(c) && c != '_') {
                    forward--; 
                    token.lexeme = extractLexeme();
                    token.line = lineNo;
                    
                    if (isKeyword(token.lexeme)) {
                        token.type = TOK_KEYWORD;
                    } else {
                        token.type = TOK_ID;
                        // >>> INTERACTION WITH SYMBOL TABLE <<<
                        // We do not just return text, we return a pointer to the DB entry
                        token.entry = ST_Insert(token.lexeme);
                    }
                    lexemeBegin = forward;
                    return token;
                }
                break;

            case 2: // Integer
                if (!isdigit(c)) {
                    forward--;
                    token.type = TOK_INT;
                    token.lexeme = extractLexeme();
                    token.line = lineNo;
                    lexemeBegin = forward;
                    return token;
                }
                break;
        }
    }
    
ret_eof:
    token.type = TOK_EOF;
    token.lexeme = strdup("EOF");
    return token;
}

// --- Main Driver ---
int main(int argc, char *argv[]) {
    if (argc < 2) { printf("Usage: %s <file.st>\n", argv[0]); return 1; }

    initLexer(argv[1]);

    // File to write token stream to (for Syntax Analyzer)
    FILE *tokenFile = fopen("tokens.out", "w");

    printf("Processing %s...\n", argv[1]);

    while (1) {
        Token t = getNextToken();
        
        if (t.type == TOK_EOF) break;

        // Output to screen
        printf("Line %d: [%s] ", t.line, t.lexeme);
        if (t.type == TOK_ID && t.entry) {
            printf(" -> Refers to Symbol Table ID: %d", t.entry->id);
        }
        printf("\n");

        // Output to Token File (Simple format for parser to read)
        // Format: TYPE LEXEME LINE
        fprintf(tokenFile, "%d %s %d\n", t.type, t.lexeme, t.line);

        free(t.lexeme);
    }

    fclose(tokenFile);
    printf("Token stream saved to 'tokens.out'\n");

    // Dump the Symbol Table for the next phase
    ST_SaveToFile("symbol_table.csv");

    return 0;
}