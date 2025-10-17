#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LENGTH 50
#define MAX_NAMES 40

// BST Node structure
typedef struct BSTNode {
    char name[MAX_NAME_LENGTH];
    struct BSTNode* left;
    struct BSTNode* right;
} BSTNode;

// Function prototypes
BSTNode* create_node(char* name);
BSTNode* insert_name(BSTNode* root, char* name);
BSTNode* search_exact(BSTNode* root, char* name);
void load_authorized_names(BSTNode** root);
int levenshtein_distance(char* str1, char* str2);
char* find_closest_match(BSTNode* root, char* input, int* min_distance);
void find_closest_helper(BSTNode* node, char* input, char** closest, int* min_distance);
void log_unrecognized_name(char* name);
void access_verification_system(BSTNode* root);
void display_menu();
int is_completely_unrecognized(char* name, int min_distance);

int main() {
    BSTNode* root = NULL;
    
    printf("=== Smart Access Control System ===\n");
    printf("Loading authorized personnel database...\n");
    
    load_authorized_names(&root);
    
    printf("System ready. %d authorized names loaded.\n\n", MAX_NAMES);
    
    access_verification_system(root);
    
    return 0;
}

BSTNode* create_node(char* name) {
    BSTNode* new_node = (BSTNode*)malloc(sizeof(BSTNode));
    strcpy(new_node->name, name);
    new_node->left = NULL;
    new_node->right = NULL;
    return new_node;
}

BSTNode* insert_name(BSTNode* root, char* name) {
    if(root == NULL) {
        return create_node(name);
    }
    
    int cmp = strcmp(name, root->name);
    if(cmp < 0) {
        root->left = insert_name(root->left, name);
    } else if(cmp > 0) {
        root->right = insert_name(root->right, name);
    }
    // If equal, name already exists - don't insert duplicate
    
    return root;
}

BSTNode* search_exact(BSTNode* root, char* name) {
    if(root == NULL || strcmp(name, root->name) == 0) {
        return root;
    }
    
    if(strcmp(name, root->name) < 0) {
        return search_exact(root->left, name);
    } else {
        return search_exact(root->right, name);
    }
}

void load_authorized_names(BSTNode** root) {
    // Sample authorized names for the secure facility
    char* authorized_names[] = {
        "Johnson", "Smith", "Williams", "Brown", "Jones",
        "Garcia", "Miller", "Davis", "Rodriguez", "Martinez",
        "Hernandez", "Lopez", "Gonzalez", "Wilson", "Anderson",
        "Thomas", "Taylor", "Moore", "Jackson", "Martin",
        "Lee", "Perez", "Thompson", "White", "Harris",
        "Sanchez", "Clark", "Ramirez", "Lewis", "Robinson",
        "Walker", "Young", "Allen", "King", "Wright",
        "Scott", "Torres", "Nguyen", "Hill", "Flores"
    };
    
    for(int i = 0; i < MAX_NAMES; i++) {
        *root = insert_name(*root, authorized_names[i]);
    }
}

int levenshtein_distance(char* str1, char* str2) {
    int len1 = strlen(str1);
    int len2 = strlen(str2);
    
    // Making a matrix to calculate edit distance
    // I looked this algorithm up online
    int matrix[len1 + 1][len2 + 1];
    
    // Set up the first row and column
    for(int i = 0; i <= len1; i++) {
        matrix[i][0] = i;
    }
    for(int j = 0; j <= len2; j++) {
        matrix[0][j] = j;
    }
    
    // Fill the matrix
    for(int i = 1; i <= len1; i++) {
        for(int j = 1; j <= len2; j++) {
            int cost = (str1[i-1] == str2[j-1]) ? 0 : 1;
            
            int deletion = matrix[i-1][j] + 1;
            int insertion = matrix[i][j-1] + 1;
            int substitution = matrix[i-1][j-1] + cost;
            
            matrix[i][j] = deletion;
            if(insertion < matrix[i][j]) matrix[i][j] = insertion;
            if(substitution < matrix[i][j]) matrix[i][j] = substitution;
        }
    }
    
    return matrix[len1][len2];
}

char* find_closest_match(BSTNode* root, char* input, int* min_distance) {
    char* closest = NULL;
    *min_distance = 999; // Initialize with large value
    
    find_closest_helper(root, input, &closest, min_distance);
    
    return closest;
}

void find_closest_helper(BSTNode* node, char* input, char** closest, int* min_distance) {
    if(node == NULL) return;
    
    int distance = levenshtein_distance(input, node->name);
    if(distance < *min_distance) {
        *min_distance = distance;
        *closest = node->name;
    }
    
    // Traverse both subtrees
    find_closest_helper(node->left, input, closest, min_distance);
    find_closest_helper(node->right, input, closest, min_distance);
}

void log_unrecognized_name(char* name) {
    FILE* log_file = fopen("unrecognized_access.log", "a");
    if(log_file != NULL) {
        time_t now = time(0);
        char* time_str = ctime(&now);
        time_str[strlen(time_str) - 1] = '\0'; // Remove newline
        
        fprintf(log_file, "[%s] Unrecognized access attempt: %s\n", time_str, name);
        fclose(log_file);
        
        printf("Access attempt logged for security review.\n");
    }
}

int is_completely_unrecognized(char* name, int min_distance) {
    // Consider it completely unrecognized if distance is more than half the name length
    int threshold = strlen(name) / 2;
    if(threshold < 3) threshold = 3; // Minimum threshold
    
    return min_distance > threshold;
}

void access_verification_system(BSTNode* root) {
    char input_name[MAX_NAME_LENGTH];
    char choice;
    
    while(1) {
        display_menu();
        printf("Enter your choice: ");
        scanf(" %c", &choice);
        
        if(choice == 'q') {
            printf("System shutting down. Goodbye!\n");
            break;
        } else if(choice == 'v') {
            printf("Enter your name: ");
            scanf("%s", input_name);
            
            // Check for exact match first
            BSTNode* exact_match = search_exact(root, input_name);
            
            if(exact_match != NULL) {
                printf("\n✓ ACCESS GRANTED\n");
                printf("Welcome, %s! Access authorized.\n\n", input_name);
            } else {
                // Find closest match for typo detection
                int min_distance;
                char* closest = find_closest_match(root, input_name, &min_distance);
                
                if(is_completely_unrecognized(input_name, min_distance)) {
                    printf("\n✗ ACCESS DENIED\n");
                    printf("Name not recognized in authorized personnel database.\n");
                    log_unrecognized_name(input_name);
                } else {
                    printf("\n⚠ ACCESS DENIED - Possible Typo Detected\n");
                    printf("Did you mean: %s?\n", closest);
                    printf("Please check spelling and try again.\n");
                }
                printf("\n");
            }
        } else {
            printf("Invalid choice. Please try again.\n");
        }
    }
}

void display_menu() {
    printf("=== Access Control Terminal ===\n");
    printf("v - Verify access (enter name)\n");
    printf("q - Quit system\n");
    printf("Status: System Online | Database: %d authorized names\n", MAX_NAMES);
    printf("================================\n");
}
