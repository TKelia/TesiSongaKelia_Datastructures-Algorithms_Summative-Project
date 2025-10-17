#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEVICES 10
#define DEVICE_ID_LENGTH 10

// Graph structure using adjacency list
typedef struct DeviceNode {
    char device_id[DEVICE_ID_LENGTH];
    struct DeviceNode* next;
} DeviceNode;

typedef struct Graph {
    char devices[MAX_DEVICES][DEVICE_ID_LENGTH];
    DeviceNode* adj_list[MAX_DEVICES];
    int device_count;
    int adj_matrix[MAX_DEVICES][MAX_DEVICES];
} Graph;

// Function prototypes
Graph* create_graph();
int find_device_index(Graph* graph, char* device_id);
int add_device(Graph* graph, char* device_id);
void add_connection(Graph* graph, char* from_device, char* to_device);
void load_communication_data(Graph* graph);
void display_adjacency_matrix(Graph* graph);
void query_device_connections(Graph* graph, char* device_id);
void display_all_connections(Graph* graph);
void display_menu();
int is_valid_device(Graph* graph, char* device_id);

int main() {
    Graph* graph = create_graph();
    char choice;
    char device_query[DEVICE_ID_LENGTH];
    
    printf("=== IoT Device Communication Mapping Tool ===\n");
    printf("Loading device communication data...\n");
    
    load_communication_data(graph);
    
    printf("System ready. %d devices loaded.\n\n", graph->device_count);
    
    while(1) {
        display_menu();
        printf("Enter your choice: ");
        scanf(" %c", &choice);
        
        switch(choice) {
            case 'q':
                printf("Enter device ID to query: ");
                scanf("%s", device_query);
                query_device_connections(graph, device_query);
                break;
            case 'm':
                display_adjacency_matrix(graph);
                break;
            case 'a':
                display_all_connections(graph);
                break;
            case 'x':
                printf("Exiting system. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
        printf("\n");
    }
    
    return 0;
}

Graph* create_graph() {
    Graph* graph = (Graph*)malloc(sizeof(Graph));
    graph->device_count = 0;
    
    // Initialize adjacency matrix to 0
    for(int i = 0; i < MAX_DEVICES; i++) {
        graph->adj_list[i] = NULL;
        for(int j = 0; j < MAX_DEVICES; j++) {
            graph->adj_matrix[i][j] = 0;
        }
    }
    
    return graph;
}

int find_device_index(Graph* graph, char* device_id) {
    for(int i = 0; i < graph->device_count; i++) {
        if(strcmp(graph->devices[i], device_id) == 0) {
            return i;
        }
    }
    return -1; // Device not found
}

int add_device(Graph* graph, char* device_id) {
    if(graph->device_count >= MAX_DEVICES) {
        printf("Maximum device limit reached!\n");
        return -1;
    }
    
    int index = find_device_index(graph, device_id);
    if(index != -1) {
        return index; // Device already exists
    }
    
    strcpy(graph->devices[graph->device_count], device_id);
    return graph->device_count++;
}

void add_connection(Graph* graph, char* from_device, char* to_device) {
    int from_index = add_device(graph, from_device);
    int to_index = add_device(graph, to_device);
    
    if(from_index == -1 || to_index == -1) {
        printf("Error adding connection between %s and %s\n", from_device, to_device);
        return;
    }
    
    // Add to adjacency list
    DeviceNode* new_node = (DeviceNode*)malloc(sizeof(DeviceNode));
    strcpy(new_node->device_id, to_device);
    new_node->next = graph->adj_list[from_index];
    graph->adj_list[from_index] = new_node;
    
    // Update adjacency matrix
    graph->adj_matrix[from_index][to_index] = 1;
}

void load_communication_data(Graph* graph) {
    // Load the predefined communication data
    printf("Loading communication logs:\n");
    
    add_connection(graph, "D001", "D002");
    printf("D001 sends data to D002\n");
    
    add_connection(graph, "D001", "D003");
    printf("D001 sends data to D003\n");
    
    add_connection(graph, "D002", "D004");
    printf("D002 sends data to D004\n");
    
    add_connection(graph, "D003", "D005");
    printf("D003 sends data to D005\n");
    
    add_connection(graph, "D004", "D005");
    printf("D004 sends data to D005\n");
    
    add_connection(graph, "D004", "D006");
    printf("D004 sends data to D006\n");
    
    add_connection(graph, "D005", "D007");
    printf("D005 sends data to D007\n");
    
    add_connection(graph, "D006", "D008");
    printf("D006 sends data to D008\n");
    
    printf("Communication data loaded successfully.\n");
}

void display_adjacency_matrix(Graph* graph) {
    printf("\n=== Adjacency Matrix ===\n");
    printf("     ");
    for(int i = 0; i < graph->device_count; i++) {
        printf("%6s", graph->devices[i]);
    }
    printf("\n");
    
    for(int i = 0; i < graph->device_count; i++) {
        printf("%s ", graph->devices[i]);
        for(int j = 0; j < graph->device_count; j++) {
            printf("%6d", graph->adj_matrix[i][j]);
        }
        printf("\n");
    }
    printf("\nNote: 1 = Direct communication, 0 = No direct communication\n");
}

void query_device_connections(Graph* graph, char* device_id) {
    int device_index = find_device_index(graph, device_id);
    
    if(device_index == -1) {
        printf("\n✗ Error: Device '%s' not found in the network.\n", device_id);
        printf("Available devices: ");
        for(int i = 0; i < graph->device_count; i++) {
            printf("%s ", graph->devices[i]);
        }
        printf("\n");
        return;
    }
    
    printf("\n=== Device %s Communication Report ===\n", device_id);
    
    // Outgoing connections
    printf("Outgoing connections (devices %s sends data to):\n", device_id);
    DeviceNode* current = graph->adj_list[device_index];
    int outgoing_count = 0;
    while(current != NULL) {
        printf("  → %s\n", current->device_id);
        current = current->next;
        outgoing_count++;
    }
    if(outgoing_count == 0) {
        printf("  None\n");
    }
    
    // Incoming connections
    printf("\nIncoming connections (devices that send data to %s):\n", device_id);
    int incoming_count = 0;
    for(int i = 0; i < graph->device_count; i++) {
        if(graph->adj_matrix[i][device_index] == 1) {
            printf("  ← %s\n", graph->devices[i]);
            incoming_count++;
        }
    }
    if(incoming_count == 0) {
        printf("  None\n");
    }
    
    printf("\nSummary: %d outgoing, %d incoming connections\n", outgoing_count, incoming_count);
}

void display_all_connections(Graph* graph) {
    printf("\n=== All Device Communications ===\n");
    for(int i = 0; i < graph->device_count; i++) {
        DeviceNode* current = graph->adj_list[i];
        while(current != NULL) {
            printf("%s → %s\n", graph->devices[i], current->device_id);
            current = current->next;
        }
    }
}

void display_menu() {
    printf("=== IoT Device Communication Mapping ===\n");
    printf("q - Query device connections\n");
    printf("m - Display adjacency matrix\n");
    printf("a - Show all connections\n");
    printf("x - Exit system\n");
    printf("========================================\n");
}

int is_valid_device(Graph* graph, char* device_id) {
    return find_device_index(graph, device_id) != -1;
}
