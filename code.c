#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME 50

// Node types representing OS directory concepts
typedef enum { SECTION, PRODUCT } NodeType;

// Tree Node Structure: First-Child Next-Sibling representation
typedef struct Node {
    char name[MAX_NAME];
    NodeType type;
    float price;                // Product Metadata
    char sku[MAX_NAME];         // Product Metadata
    struct Node *parent;        // Pointer to parent for "back" navigation
    struct Node *firstChild;    // Pointer to the first item/subcategory inside
    struct Node *nextSibling;   // Pointer to the next item in the same category
} Node;

// Global State
Node *root = NULL;              // The Marketplace (MFD)
Node *currentStore = NULL;      // The Active Seller (UFD)
Node *currentDir = NULL;        // The Current Working Directory (CWD)
char activeUser[MAX_NAME] = "guest";

// Function Prototypes
Node* create_node(const char *name, NodeType type, Node *parent);
Node* find_child(Node *parent, const char *name);
void open_store(const char *name);
void exit_store();
void add_section(const char *name);
void list_product(const char *name, float price, const char *sku);
void enter_section(const char *name);
void list_items();
void inspect_product(const char *name);
void print_path(Node *node);

int main() {
    // Initialize Marketplace Root (MFD)
    root = create_node("Marketplace", SECTION, NULL);
    
    char input[256], cmd[30], arg1[MAX_NAME], arg2[MAX_NAME];
    float priceArg;

    printf("==========================================\n");
    printf("  MULTI-VENDOR E-COMMERCE BACKEND (VFS)   \n");
    printf("==========================================\n");
    printf("Type 'help' for the Merchant Console menu.\n\n");

    while (1) {
        // Display Project-based Prompt
        if (currentStore == NULL) {
            printf("guest@marketplace:~$ ");
        } else {
            printf("%s@store:", activeUser);
            print_path(currentDir);
            printf("$ ");
        }

        if (!fgets(input, sizeof(input), stdin)) break;
        
        int count = sscanf(input, "%s %s %f %s", cmd, arg1, &priceArg, arg2);
        if (count < 1) continue;

        if (strcmp(cmd, "help") == 0) {
            printf("\nMerchant Console Commands:\n");
            printf("  open_store [name]      - Access/Register a vendor store\n");
            printf("  exit_store             - Close current store session\n");
            printf("  add_section [name]     - Create a new product category\n");
            printf("  list_product [n] [p] [s]- Add product (Name, Price, SKU)\n");
            printf("  enter_section [name]   - Move into a section (use 'back' to go up)\n");
            printf("  list_items             - Display everything in current section\n");
            printf("  inspect [name]         - View specific product details\n");
            printf("  exit                   - Shut down system\n\n");
        } 
        else if (strcmp(cmd, "open_store") == 0) {
            if (count < 2) printf("Usage: open_store [name]\n");
            else open_store(arg1);
        }
        else if (strcmp(cmd, "exit_store") == 0) {
            exit_store();
        }
        else if (strcmp(cmd, "add_section") == 0) {
            if (count < 2) printf("Usage: add_section [name]\n");
            else add_section(arg1);
        }
        else if (strcmp(cmd, "list_product") == 0) {
            if (count < 4) printf("Usage: list_product [name] [price] [sku]\n");
            else list_product(arg1, priceArg, arg2);
        }
        else if (strcmp(cmd, "enter_section") == 0) {
            if (count < 2) printf("Usage: enter_section [name]\n");
            else enter_section(arg1);
        }
        else if (strcmp(cmd, "list_items") == 0) {
            list_items();
        }
        else if (strcmp(cmd, "inspect") == 0) {
            if (count < 2) printf("Usage: inspect [name]\n");
            else inspect_product(arg1);
        }
        else if (strcmp(cmd, "exit") == 0) {
            break;
        }
        else {
            printf("Command not recognized. Type 'help'.\n");
        }
    }
    return 0;
}

// Memory allocation for tree nodes
Node* create_node(const char *name, NodeType type, Node *parent) {
    Node *n = (Node*)malloc(sizeof(Node));
    strcpy(n->name, name);
    n->type = type;
    n->price = 0.0;
    n->parent = parent;
    n->firstChild = NULL;
    n->nextSibling = NULL;
    return n;
}

// Traverses sibling list to find a child by name
Node* find_child(Node *parent, const char *name) {
    if (!parent) return NULL;
    Node *curr = parent->firstChild;
    while (curr) {
        if (strcmp(curr->name, name) == 0) return curr;
        curr = curr->nextSibling;
    }
    return NULL;
}

// Logic for MFD -> UFD transition
void open_store(const char *name) {
    Node *store = find_child(root, name);
    if (!store) {
        store = create_node(name, SECTION, root);
        if (!root->firstChild) root->firstChild = store;
        else {
            Node *temp = root->firstChild;
            while (temp->nextSibling) temp = temp->nextSibling;
            temp->nextSibling = store;
        }
        printf(">>> New Storefront '%s' registered in MFD.\n", name);
    }
    strcpy(activeUser, name);
    currentStore = store;
    currentDir = store;
    printf(">>> Storefront '%s' opened.\n", name);
}

void exit_store() {
    currentStore = NULL;
    currentDir = NULL;
    strcpy(activeUser, "guest");
    printf(">>> Store session closed.\n");
}

// Logic for creating sub-directories (Sections)
void add_section(const char *name) {
    if (!currentDir) { printf("Error: No store open.\n"); return; }
    if (find_child(currentDir, name)) {
        printf("Error: Section '%s' already exists.\n", name);
        return;
    }
    Node *n = create_node(name, SECTION, currentDir);
    if (!currentDir->firstChild) currentDir->firstChild = n;
    else {
        Node *temp = currentDir->firstChild;
        while (temp->nextSibling) temp = temp->nextSibling;
        //temp->sibling = n; // Standard sibling link
        temp->nextSibling = n;
    }
    printf(">>> Section '%s' added to inventory.\n", name);
}

// Logic for creating files (Products)
void list_product(const char *name, float price, const char *sku) {
    if (!currentDir) return;
    if (find_child(currentDir, name)) {
        printf("Error: Product '%s' already exists here.\n", name);
        return;
    }
    Node *n = create_node(name, PRODUCT, currentDir);
    n->price = price;
    strcpy(n->sku, sku);
    if (!currentDir->firstChild) currentDir->firstChild = n;
    else {
        Node *temp = currentDir->firstChild;
        while (temp->nextSibling) temp = temp->nextSibling;
        temp->nextSibling = n;
    }
    printf(">>> Product '%s' listed successfully.\n", name);
}

// Path Traversal Logic
void enter_section(const char *name) {
    if (!currentDir) return;
    if (strcmp(name, "back") == 0) {
        if (currentDir != currentStore) currentDir = currentDir->parent;
        else printf("Error: Already at store root.\n");
        return;
    }
    Node *target = find_child(currentDir, name);
    if (target && target->type == SECTION) {
        currentDir = target;
    } else {
        printf("Error: Section '%s' not found.\n", name);
    }
}

// Directory Listing (ls equivalent)
void list_items() {
    if (!currentDir) return;
    Node *curr = currentDir->firstChild;
    printf("Inventory Items in ");
    print_path(currentDir);
    printf(":\n");
    if (!curr) { printf("  (Empty)\n"); return; }
    while (curr) {
        printf("  %s %-15s\n", (curr->type == SECTION ? "[SEC]" : "[PRD]"), curr->name);
        curr = curr->nextSibling;
    }
}

// File Inspection (cat equivalent)
void inspect_product(const char *name) {
    Node *target = find_child(currentDir, name);
    if (target && target->type == PRODUCT) {
        printf("\n--- Product Details ---\n");
        printf("Name:  %s\n", target->name);
        printf("Price: $%.2f\n", target->price);
        printf("SKU:   %s\n", target->sku);
        printf("Path:  "); print_path(target); printf("\n\n");
    } else {
        printf("Error: Product '%s' not found.\n", name);
    }
}

void print_path(Node *node) {
    if (!node || node == currentStore) {
        printf("~");
        return;
    }
    print_path(node->parent);
    printf("/%s", node->name);
}