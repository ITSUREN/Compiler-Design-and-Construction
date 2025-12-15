#include "compiler.h"

// Helper to check if two types are compatible
int checkTypeCompatibility(char *type1, char *type2) {
    if (!type1 || !type2) return 0;
    // Simple logic: must be identical (e.g., "int" == "int")
    if (strcmp(type1, type2) == 0) return 1;
    return 0;
}

// Recursive function to analyze the tree
void semanticAnalysis(TreeNode *node) {
    if (node == NULL) return;

    // 1. First, analyze all children (Post-order traversal)
    // We go down to the leaves (literals, vars) and come back up
    for (int i = 0; i < node->childCount; i++) {
        semanticAnalysis(node->children[i]);
    }

    // 2. Now analyze the current node based on children's data

    // --- CASE: Integer Literal ---
    if (strcmp(node->label, "IntLit") == 0) {
        node->inferredType = strdup("int");
    }

    // --- CASE: Variable Usage (IdVar) ---
    // (Note: In parser.y, expression -> ID creates "IdVar")
    else if (strcmp(node->label, "IdVar") == 0) {
        // Child 0 is the Name Node (e.g. "x")
        if (node->childCount > 0) {
            char *varName = node->children[0]->label;
            Symbol *sym = ST_Lookup(varName);
            
            // Check 1: Is it declared?
            if (sym == NULL || strcmp(sym->type, "unknown") == 0) {
                printf("Semantic Error: Variable '%s' used but not declared (or type unknown).\n", varName);
                node->inferredType = strdup("error");
            } else {
                node->inferredType = strdup(sym->type);
            }
        }
    }

    // --- CASE: Addition/Subtraction ---
    else if (strcmp(node->label, "Add") == 0) {
        TreeNode *left = node->children[0];
        TreeNode *right = node->children[1];

        if (left->inferredType && right->inferredType) {
            if (checkTypeCompatibility(left->inferredType, "int") && 
                checkTypeCompatibility(right->inferredType, "int")) {
                node->inferredType = strdup("int"); // Result is int
            } else {
                printf("Semantic Error: Type Mismatch in Addition. LHS=%s, RHS=%s\n", 
                       left->inferredType, right->inferredType);
                node->inferredType = strdup("error");
            }
        }
    }

    // --- CASE: Assignment ---
    else if (strcmp(node->label, "Assign") == 0) {
        // Child 0: Target Name (e.g. "x") - NOTE: In parser, Child 0 is just a Label Node
        // Child 1: Expression Node
        
        char *targetName = node->children[0]->label;
        TreeNode *expr = node->children[1];

        Symbol *sym = ST_Lookup(targetName);
        
        if (!sym) {
             printf("Semantic Error: Assignment to undeclared variable '%s'\n", targetName);
        } else {
            // Check compatibility
            if (!checkTypeCompatibility(sym->type, expr->inferredType)) {
                 printf("Semantic Error: Cannot assign type '%s' to variable '%s' (type '%s')\n",
                        expr->inferredType, targetName, sym->type);
            } else {
                // printf("Semantic Check Passed: Assigning to %s\n", targetName);
            }
        }
    }
}