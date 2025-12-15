#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "compiler.h"

static Symbol *head = NULL;
static int global_id_counter = 0;

void initSymbolTable() {
    head = NULL;
    global_id_counter = 0;
}

// Search for an existing identifier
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

// Insert a new identifier (if it doesn't exist)
Symbol* ST_Insert(char *name) {
    // Check if exists first (Uniqueness constraint)
    Symbol *existing = ST_Lookup(name);
    if (existing) return existing;

    // Create new entry
    Symbol *newSym = (Symbol*)malloc(sizeof(Symbol));
    newSym->id = ++global_id_counter;
    newSym->name = strdup(name); // Copy string
    newSym->type = strdup("unknown"); // To be filled by Parser later
    newSym->scopeLevel = 0;      // To be handled later
    newSym->next = head;         // Add to front (O(1))
    
    head = newSym;
    return newSym;
}

// --- Persistence Layer ---

// Save the state of the symbol table to a file
void ST_SaveToFile(const char *filename) {
    FILE *fp = fopen(filename, "w");
    if (!fp) { perror("ST Save Error"); return; }
    
    fprintf(fp, "ID,NAME,TYPE,SCOPE\n"); // CSV Header
    Symbol *current = head;
    while(current != NULL) {
        fprintf(fp, "%d,%s,%s,%d\n", 
            current->id, current->name, current->type, current->scopeLevel);
        current = current->next;
    }
    fclose(fp);
    printf("[Symbol Table] Saved to %s\n", filename);
}

// Load the symbol table (Used by Parser in the next assignment)
void ST_LoadFromFile(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (!fp) { return; } // No table exists yet
    
    char lineBuffer[256];
    fgets(lineBuffer, 256, fp); // Skip header
    
    while(fgets(lineBuffer, 256, fp)) {
        int id, scope;
        char name[100], type[50];
        // Parse CSV line
        sscanf(lineBuffer, "%d,%[^,],%[^,],%d", &id, name, type, &scope);
        
        // Reconstruct in memory
        Symbol *newSym = (Symbol*)malloc(sizeof(Symbol));
        newSym->id = id;
        newSym->name = strdup(name);
        newSym->type = strdup(type);
        newSym->scopeLevel = scope;
        newSym->next = head;
        head = newSym;
        
        if (id > global_id_counter) global_id_counter = id;
    }
    fclose(fp);
}