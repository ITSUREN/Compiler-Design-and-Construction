#ifndef COMPILER_H
#define COMPILER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// --- Symbol Table Entry ---
typedef struct Symbol {
    int id;              // Unique ID
    char *name;          // Name (x, count, etc.)
    char *type;          // Type (int, float - filled later)
    int scopeLevel;      // Scope depth
    struct Symbol *next; // Linked List
} Symbol;

// --- AST Node (Parse Tree) ---
typedef struct TreeNode {
    char *label;
    struct TreeNode *children[4]; // Max 4 children for simplicity
    int childCount;
} TreeNode;

// --- Function Prototypes ---

// Symbol Table
void initSymbolTable();
Symbol* ST_Insert(char *name);
void ST_SaveToFile(const char *filename);

// Parse Tree (The missing implementations were here)
TreeNode* createNode(char *label);
void addChild(TreeNode *parent, TreeNode *child);
void printTree(TreeNode *root, int level);

#endif