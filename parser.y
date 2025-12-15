%{
#include <stdio.h>
#include <stdlib.h>
#include "compiler.h"

int yylex(); 
int yyerror(char *s);
extern int lineNo; 

// >>> IMPORTANT: Declare yyin so we can assign the file to it <<<
extern FILE *yyin;

TreeNode *root; 
%}

%union {
    char *sValue;    
    Symbol *sym;     
    TreeNode *node;  
}

%token <sValue> KW_INT KW_IF KW_ELSE KW_WHILE
%token <sValue> INT_LIT 
%token <sym> ID 
%token <sValue> OP_ASSIGN OP_PLUS OP_MINUS 
%token SEMI LPAREN RPAREN LBRACE RBRACE

%type <node> program statement_list statement expression block

%left OP_PLUS OP_MINUS

%%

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
    KW_INT ID SEMI {
        $$ = createNode("Decl");
        char buf[50]; sprintf(buf, "Type: int");
        addChild($$, createNode(buf));
        addChild($$, createNode($2->name)); 
        ST_SetType($2->name, "int"); 
    }
    | ID OP_ASSIGN expression SEMI {
        $$ = createNode("Assign");
        addChild($$, createNode($1->name)); 
        addChild($$, $3);                   
    }
    | KW_IF LPAREN expression RPAREN block {
        $$ = createNode("IfStmt");
        addChild($$, $3); 
        addChild($$, $5); 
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

int main(int argc, char **argv) {
    // 1. Check arguments
    if (argc < 2) {
        printf("Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    // 2. Open the file
    yyin = fopen(argv[1], "r");
    if (!yyin) {
        perror("Error opening file");
        return 1;
    }

    // 3. Initialize Symbol Table
    initSymbolTable();
    
    // 4. Start Parsing
    printf("Parsing file: %s...\n", argv[1]);
    yyparse(); 

    // 5. Semantic Analysis
    printf("\n--- Parse Tree ---\n");
    printTree(root, 0);

    printf("\n--- Semantic Analysis ---\n");
    semanticAnalysis(root);

    ST_SaveToFile("symbol_table.csv");
    
    // Close file
    fclose(yyin);
    return 0;
}

int yyerror(char *s) {
    fprintf(stderr, "Error on line %d: %s\n", lineNo, s);
    return 1;
}