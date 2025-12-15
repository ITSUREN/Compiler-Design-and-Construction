#include "compiler.h"

// --- Global State for Symbol Table ---
static Symbol *head = NULL;
static int global_id_counter = 0;

void initSymbolTable() {
    head = NULL;
    global_id_counter = 0;
}

// Check if name exists, otherwise create new
Symbol* ST_Insert(char *name) {
    // 1. Search first (linear search)
    Symbol *current = head;
    while (current != NULL) {
        if (strcmp(current->name, name) == 0) {
            return current; // Found existing
        }
        current = current->next;
    }

    // 2. Not found, create new
    Symbol *newSym = (Symbol*)malloc(sizeof(Symbol));
    newSym->id = ++global_id_counter;
    newSym->name = strdup(name);
    newSym->type = strdup("unknown"); // Will be updated by semantic analysis
    newSym->scopeLevel = 0;           // Default global scope for now
    newSym->next = head;              // Add to front of list
    head = newSym;
    
    return newSym;
}

void ST_SaveToFile(const char *filename) {
    FILE *fp = fopen(filename, "w");
    if (!fp) { perror("ST Save Error"); return; }
    
    fprintf(fp, "ID,NAME,TYPE,SCOPE\n");
    Symbol *current = head;
    while(current != NULL) {
        fprintf(fp, "%d,%s,%s,%d\n", 
            current->id, current->name, current->type, current->scopeLevel);
        current = current->next;
    }
    fclose(fp);
    printf("[Symbol Table] Saved to %s\n", filename);
}

// ==========================================
//   PARSE TREE IMPLEMENTATION (WAS MISSING)
// ==========================================

TreeNode* createNode(char *label) {
    TreeNode *node = (TreeNode*)malloc(sizeof(TreeNode));
    node->label = strdup(label);
    node->childCount = 0;
    for(int i = 0; i < 4; i++) {
        node->children[i] = NULL;
    }
    return node;
}

void addChild(TreeNode *parent, TreeNode *child) {
    if (parent == NULL || child == NULL) return;
    
    if (parent->childCount < 4) {
        parent->children[parent->childCount++] = child;
    } else {
        fprintf(stderr, "Error: Max children exceeded for node %s\n", parent->label);
    }
}

void printTree(TreeNode *root, int level) {
    if (root == NULL) return;
    
    // Indentation for visual tree
    for (int i = 0; i < level; i++) printf("    | ");
    
    printf("-> %s\n", root->label);
    
    for (int i = 0; i < root->childCount; i++) {
        printTree(root->children[i], level + 1);
    }
}