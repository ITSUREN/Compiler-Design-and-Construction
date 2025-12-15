#include "compiler.h"

static Symbol *head = NULL;
static int global_id_counter = 0;

void initSymbolTable() {
    head = NULL;
    global_id_counter = 0;
}

Symbol* ST_Lookup(char *name) {
    Symbol *current = head;
    while (current != NULL) {
        if (strcmp(current->name, name) == 0) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

Symbol* ST_Insert(char *name) {
    Symbol *existing = ST_Lookup(name);
    if (existing) return existing;

    Symbol *newSym = (Symbol*)malloc(sizeof(Symbol));
    newSym->id = ++global_id_counter;
    newSym->name = strdup(name);
    newSym->type = strdup("unknown"); 
    newSym->scopeLevel = 0;
    newSym->next = head;
    head = newSym;
    return newSym;
}

// NEW: Updates the type of a symbol (used by Parser)
void ST_SetType(char *name, char *type) {
    Symbol *sym = ST_Lookup(name);
    if (sym) {
        if (sym->type) free(sym->type);
        sym->type = strdup(type);
    }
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
    node->inferredType = NULL;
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