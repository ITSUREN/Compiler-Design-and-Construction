%{
#include <stdio.h>
#include <stdlib.h>
#include "compiler.h"

// Stuff needed for the C-glue
int yylex(); 
int yyerror(char *s);
extern int lineNo; // From Lexer

TreeNode *root; // The top of our result tree
%}

/* The Union defines the types of yylval */
%union {
    char *sValue;    // For strings (integers, operators)
    Symbol *sym;     // For IDs (pointer to symbol table)
    TreeNode *node;  // For Non-Terminals (Statement, Expr)
}

/* Tokens declaration */
%token <sValue> KW_INT KW_IF KW_ELSE KW_WHILE
%token <sValue> INT_LIT 
%token <sym> ID 
%token <sValue> OP_ASSIGN OP_PLUS OP_MINUS 
%token SEMI LPAREN RPAREN LBRACE RBRACE

/* Non-Terminals return TreeNodes */
%type <node> program statement_list statement expression block

/* Operator Precedence (Optional, but good for math) */
%left OP_PLUS OP_MINUS

%%

/* --- GRAMMAR RULES --- */

program:
    statement_list { root = createNode("Program"); addChild(root, $1); }
    ;

statement_list:
    statement statement_list {
        $$ = createNode("Seq");
        addChild($$, $1);
        if ($2) addChild($$, $2);
    }
    | /* epsilon */ { $$ = NULL; }
    ;

statement:
    /* Declaration: int x; */
    KW_INT ID SEMI {
        $$ = createNode("Decl");
        char buf[50]; sprintf(buf, "Type: int");
        addChild($$, createNode(buf));
        addChild($$, createNode($2->name)); // $2 is the Symbol* from Lexer
    }
    /* Assignment: x = expr; */
    | ID OP_ASSIGN expression SEMI {
        $$ = createNode("Assign");
        addChild($$, createNode($1->name));
        addChild($$, $3);
    }
    /* If Statement */
    | KW_IF LPAREN expression RPAREN block {
        $$ = createNode("IfStmt");
        addChild($$, $3); // Condition
        addChild($$, $5); // Body
    }
    ;

block:
    LBRACE statement_list RBRACE {
        $$ = createNode("Block");
        addChild($$, $2);
    }
    ;

expression:
    INT_LIT {
        $$ = createNode("IntLit");
        addChild($$, createNode($1));
    }
    | ID {
        $$ = createNode("IdVar");
        addChild($$, createNode($1->name));
    }
    | expression OP_PLUS expression {
        $$ = createNode("Add");
        addChild($$, $1); addChild($$, $3);
    }
    ;

%%

/* --- C CODE SECTION --- */

int main(int argc, char **argv) {
    if (argc > 1) {
        extern FILE *yyin;
        yyin = fopen(argv[1], "r");
        if (!yyin) { perror(argv[1]); return 1; }
    }

    initSymbolTable();
    
    printf("Parsing...\n");
    yyparse(); // Calls the parser engine
    
    printf("\n--- Parse Tree ---\n");
    printTree(root, 0);
    
    ST_SaveToFile("symbol_table.csv");
    return 0;
}

int yyerror(char *s) {
    fprintf(stderr, "Error on line %d: %s\n", lineNo, s);
    return 1;
}