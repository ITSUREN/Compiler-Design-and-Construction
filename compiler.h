#ifndef COMPILER_H
#define COMPILER_H

#include <stdio.h>

// --- Token Types ---
typedef enum {
    TOK_EOF, TOK_ERROR,
    TOK_ID,      // Points to Symbol Table
    TOK_KEYWORD, // if, else, etc.
    TOK_INT,     // Integer literals
    TOK_OP,      // +, -, =
    TOK_SEMI,    // ;
    TOK_LBRACE, TOK_RBRACE, TOK_LPAREN, TOK_RPAREN
} TokenType;

// --- Symbol Table Entry (The "DB" Row) ---
typedef struct Symbol {
    int id;             // Unique ID (Primary Key)
    char *name;         // variable name
    char *type;         // data type (filled in Syntax/Semantic phase)
    int scopeLevel;     // scope depth
    struct Symbol *next; // Linked list pointer
} Symbol;

// --- Token Structure ---
typedef struct {
    TokenType type;
    char *lexeme;       // The string representation
    int line;
    Symbol *entry;      // Pointer to Symbol Table entry (if type is TOK_ID)
} Token;

// --- Public Function Prototypes ---

// Symbol Table "DB" API
void initSymbolTable();
Symbol* ST_Lookup(char *name);
Symbol* ST_Insert(char *name);
void ST_SaveToFile(const char *filename); // Exports DB for the next phase
void ST_LoadFromFile(const char *filename); // Imports DB (for the Parser)

// Lexer API
void initLexer(const char *filename);
Token getNextToken();

#endif