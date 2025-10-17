#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#define MAX_LOCATIONS 10
#define LOCATION_NAME_LENGTH 20
#define INF INT_MAX

// Graph structure for road network
typedef struct {
    char locations[MAX_LOCATIONS][LOCATION_NAME_LENGTH];
    int adj_matrix[MAX_LOCATIONS][MAX_LOCATIONS];
    int location_count;
} RoadNetwork;

// Function prototypes
RoadNetwork* create_network();
int find_location_index(RoadNetwork* network, char* location);
int add_location(RoadNetwork* network, char* location);
void add_road(RoadNetwork* network, char* from, char* to, int travel_time);
void load_road_network(RoadNetwork* network);
void dijkstra(RoadNetwork* network, int start_index, int distances[], int previous[]);
void print_shortest_path(RoadNetwork* network, int start, int end, int previous[]);
void find_route_to_emergency(RoadNetwork* network, char* start_location);
void display_network(RoadNetwork* network);
void display_menu();

int main() {
    RoadNetwork* network = create_network();
    char choice;
    char start_location[LOCATION_NAME_LENGTH];
    
    printf("=== Emergency Route Optimization System ===\n");
    printf("Loading city road network...\n");
    
    load_road_network(network);
    
    printf("Road network loaded successfully.\n");
    printf("Emergency Site: %s\n\n", network->locations[5]); // Emergency Site is at index 5
    
    while(1) {
        display_menu();
        printf("Enter your choice: ");
        scanf(" %c", &choice);
        
        switch(choice) {
            case 'r':
                printf("Enter starting location: ");
                scanf("%s", start_location);
                find_route_to_emergency(network, start_location);
                break;
            case 'n':
                display_network(network);
                break;
            case 'x':
                printf("System shutting down. Stay safe!\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
        printf("\n");
    }
    
    return 0;
}

RoadNetwork* create_network() {
    RoadNetwork* network = (RoadNetwork*)malloc(sizeof(RoadNetwork));
    network->location_count = 0;
    
    // Initialize adjacency matrix with infinity (no direct connection)
    for(int i = 0; i < MAX_LOCATIONS; i++) {
        for(int j = 0; j < MAX_LOCATIONS; j++) {
            if(i == j) {
                network->adj_matrix[i][j] = 0; // Distance to self is 0
            } else {
                network->adj_matrix[i][j] = INF;
            }
        }
    }
    
    return network;
}

int find_location_index(RoadNetwork* network, char* location) {
    for(int i = 0; i < network->location_count; i++) {
        if(strcmp(network->locations[i], location) == 0) {
            return i;
        }
    }
    return -1;
}

int add_location(RoadNetwork* network, char* location) {
    if(network->location_count >= MAX_LOCATIONS) {
        printf("Maximum location limit reached!\n");
        return -1;
    }
    
    int index = find_location_index(network, location);
    if(index != -1) {
        return index; // Location already exists
    }
    
    strcpy(network->locations[network->location_count], location);
    return network->location_count++;
}

void add_road(RoadNetwork* network, char* from, char* to, int travel_time) {
    int from_index = add_location(network, from);
    int to_index = add_location(network, to);
    
    if(from_index == -1 || to_index == -1) {
        printf("Error adding road between %s and %s\n", from, to);
        return;
    }
    
    // Roads are bidirectional
    network->adj_matrix[from_index][to_index] = travel_time;
    network->adj_matrix[to_index][from_index] = travel_time;
}

void load_road_network(RoadNetwork* network) {
    printf("Building road network:\n");
    
    // Add roads based on the given network
    add_road(network, "Dispatch_Center", "Sector_A", 10);
    printf("Dispatch Center ↔ Sector A (10 min)\n");
    
    add_road(network, "Dispatch_Center", "Sector_D", 30);
    printf("Dispatch Center ↔ Sector D (30 min)\n");
    
    add_road(network, "Sector_A", "Sector_B", 10);
    printf("Sector A ↔ Sector B (10 min)\n");
    
    add_road(network, "Sector_B", "Emergency_Site", 15);
    printf("Sector B ↔ Emergency Site (15 min)\n");
    
    add_road(network, "Sector_D", "Emergency_Site", 5);
    printf("Sector D ↔ Emergency Site (5 min)\n");
    
    add_road(network, "Sector_B", "Junction_C", 3);
    printf("Sector B ↔ Junction C (3 min)\n");
    
    add_road(network, "Junction_C", "Sector_E", 6);
    printf("Junction C ↔ Sector E (6 min)\n");
    
    add_road(network, "Sector_E", "Emergency_Site", 4);
    printf("Sector E ↔ Emergency Site (4 min)\n");
    
    printf("Road network construction complete.\n");
}

void dijkstra(RoadNetwork* network, int start_index, int distances[], int previous[]) {
    int visited[MAX_LOCATIONS] = {0};
    
    // Set up the arrays - this took me forever to get right
    for(int i = 0; i < network->location_count; i++) {
        distances[i] = INF;
        previous[i] = -1;
    }
    distances[start_index] = 0;
    
    for(int count = 0; count < network->location_count - 1; count++) {
        // Find the closest unvisited vertex
        int min_distance = INF;
        int min_index = -1;
        
        for(int v = 0; v < network->location_count; v++) {
            if(!visited[v] && distances[v] < min_distance) {
                min_distance = distances[v];
                min_index = v;
            }
        }
        
        if(min_index == -1) break; // No more reachable vertices
        
        visited[min_index] = 1;
        
        // Update distances to adjacent vertices
        for(int v = 0; v < network->location_count; v++) {
            if(!visited[v] && 
               network->adj_matrix[min_index][v] != INF &&
               distances[min_index] != INF &&
               distances[min_index] + network->adj_matrix[min_index][v] < distances[v]) {
                
                distances[v] = distances[min_index] + network->adj_matrix[min_index][v];
                previous[v] = min_index;
            }
        }
    }
}

void print_shortest_path(RoadNetwork* network, int start, int end, int previous[]) {
    if(previous[end] == -1) {
        printf("%s", network->locations[start]);
        return;
    }
    
    print_shortest_path(network, start, previous[end], previous);
    printf(" → %s", network->locations[end]);
}

void find_route_to_emergency(RoadNetwork* network, char* start_location) {
    int start_index = find_location_index(network, start_location);
    int emergency_index = find_location_index(network, "Emergency_Site");
    
    if(start_index == -1) {
        printf("\n✗ Error: Starting location '%s' not found in road network.\n", start_location);
        printf("Available locations: ");
        for(int i = 0; i < network->location_count; i++) {
            printf("%s ", network->locations[i]);
        }
        printf("\n");
        return;
    }
    
    if(emergency_index == -1) {
        printf("Error: Emergency Site not found in network!\n");
        return;
    }
    
    int distances[MAX_LOCATIONS];
    int previous[MAX_LOCATIONS];
    
    dijkstra(network, start_index, distances, previous);
    
    printf("\n=== EMERGENCY ROUTE CALCULATION ===\n");
    printf("From: %s\n", start_location);
    printf("To: Emergency Site\n");
    
    if(distances[emergency_index] == INF) {
        printf("✗ No route available to Emergency Site!\n");
        return;
    }
    
    printf("\n✓ OPTIMAL ROUTE FOUND:\n");
    printf("Path: ");
    print_shortest_path(network, start_index, emergency_index, previous);
    printf("\n");
    printf("Total Travel Time: %d minutes\n", distances[emergency_index]);
    
    printf("\n🚨 DISPATCH IMMEDIATELY! 🚨\n");
}

void display_network(RoadNetwork* network) {
    printf("\n=== Road Network Overview ===\n");
    printf("Locations (%d total):\n", network->location_count);
    for(int i = 0; i < network->location_count; i++) {
        printf("  %d. %s\n", i+1, network->locations[i]);
    }
    
    printf("\nRoad Connections:\n");
    for(int i = 0; i < network->location_count; i++) {
        for(int j = i+1; j < network->location_count; j++) {
            if(network->adj_matrix[i][j] != INF) {
                printf("  %s ↔ %s (%d min)\n", 
                       network->locations[i], 
                       network->locations[j], 
                       network->adj_matrix[i][j]);
            }
        }
    }
}

void display_menu() {
    printf("=== Emergency Dispatch System ===\n");
    printf("r - Calculate route to Emergency Site\n");
    printf("n - View road network\n");
    printf("x - Exit system\n");
    printf("=================================\n");
}
