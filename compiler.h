#ifndef COMPILER_H
#define COMPILER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// --- Symbol Table Entry ---
typedef struct Symbol {
    int id;
    char *name;
    char *type;          // "int", "unknown", etc.
    int scopeLevel;
    struct Symbol *next;
} Symbol;

// --- AST Node ---
typedef struct TreeNode {
    char *label;
    struct TreeNode *children[4];
    int childCount;
    char *inferredType;  // NEW: To store type (e.g., "int") for expressions
} TreeNode;

// --- API Functions ---
void initSymbolTable();
Symbol* ST_Insert(char *name);
Symbol* ST_Lookup(char *name);        // NEW: Needed for semantic check
void ST_SetType(char *name, char *type); // NEW: To update "unknown" to "int"
void ST_SaveToFile(const char *filename);

TreeNode* createNode(char *label);
void addChild(TreeNode *parent, TreeNode *child);
void printTree(TreeNode *root, int level);

// --- SEMANTIC ANALYSIS API ---
void semanticAnalysis(TreeNode *root); // NEW: The entry point

#endif