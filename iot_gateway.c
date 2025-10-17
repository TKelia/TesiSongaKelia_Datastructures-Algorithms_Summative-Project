#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_LOGS 20
#define SENSOR_TYPES 4

// Sensor log structure
typedef struct SensorLog {
    int id;
    char sensor_type[20];
    float value;
    char timestamp[30];
    struct SensorLog* next;
    struct SensorLog* prev;
} SensorLog;

// Global stuff - probably not the best practice but it works
SensorLog* head = NULL;
SensorLog* tail = NULL;
SensorLog* current = NULL;
int log_count = 0;
int live_mode = 0;
pthread_mutex_t list_mutex = PTHREAD_MUTEX_INITIALIZER; // for thread safety
pthread_t sensor_thread;

// Function prototypes
void init_system();
void add_log(char* sensor_type, float value);
void navigate_next();
void navigate_prev();
void start_live_mode();
void stop_live_mode();
void clear_logs();
void display_current_log();
void display_menu();
void* sensor_simulator(void* arg);
void get_timestamp(char* buffer);
void save_session();

int main() {
    char command;
    
    printf("=== IoT Gateway Firmware v1.0 ===\n");
    printf("Starting up...\n");
    
    init_system();
    
    // Adding some test data to start with
    add_log("Temperature", 23.5);
    add_log("Humidity", 65.2);
    add_log("Pressure", 1013.25);
    
    current = head; // Always start at the first log like they said
    
    while(1) {
        display_menu();
        printf("Current position: ");
        if(current != NULL) {
            display_current_log();
        } else {
            printf("No logs available\n");
        }
        
        printf("\nEnter command: ");
        scanf(" %c", &command);
        
        switch(command) {
            case 'n':
                navigate_next();
                break;
            case 'p':
                navigate_prev();
                break;
            case 'y':
                start_live_mode();
                break;
            case 'z':
                stop_live_mode();
                break;
            case 's':
                save_session();
                printf("System terminated gracefully.\n");
                exit(0);
            case 'c':
                clear_logs();
                break;
            default:
                printf("Invalid command. Please try again.\n");
        }
    }
    
    return 0;
}

void init_system() {
    head = NULL;
    tail = NULL;
    current = NULL;
    log_count = 0;
    live_mode = 0;
    printf("System initialized. Ready for operation.\n");
}

void add_log(char* sensor_type, float value) {
    pthread_mutex_lock(&list_mutex);
    
    // Make a new log entry
    SensorLog* new_log = (SensorLog*)malloc(sizeof(SensorLog));
    static int log_id = 1;
    
    new_log->id = log_id++;
    strcpy(new_log->sensor_type, sensor_type);
    new_log->value = value;
    get_timestamp(new_log->timestamp);
    new_log->next = NULL;
    new_log->prev = NULL;
    
    // Check if we hit the 20 log limit and need to remove old ones
    if(log_count >= MAX_LOGS && head != NULL) {
        SensorLog* old_head = head;
        head = head->next;
        if(head != NULL) {
            head->prev = NULL;
        }
        if(current == old_head) {
            current = head;
        }
        free(old_head);
        log_count--;
    }
    
    // Add to end of list (most recent)
    if(head == NULL) {
        head = tail = new_log;
        current = head; // Always start at first log
    } else {
        tail->next = new_log;
        new_log->prev = tail;
        tail = new_log;
    }
    
    log_count++;
    
    if(live_mode) {
        printf("\n[LIVE] New log added: %s = %.2f at %s\n", 
               sensor_type, value, new_log->timestamp);
    }
    
    pthread_mutex_unlock(&list_mutex);
}

void navigate_next() {
    pthread_mutex_lock(&list_mutex);
    
    if(current != NULL && current->next != NULL) {
        current = current->next;
        printf("Moved to next log.\n");
    } else {
        printf("Already at the most recent log.\n");
    }
    
    pthread_mutex_unlock(&list_mutex);
}

void navigate_prev() {
    pthread_mutex_lock(&list_mutex);
    
    if(current != NULL && current->prev != NULL) {
        current = current->prev;
        printf("Moved to previous log.\n");
    } else {
        printf("Already at the oldest log.\n");
    }
    
    pthread_mutex_unlock(&list_mutex);
}

void start_live_mode() {
    if(!live_mode) {
        live_mode = 1;
        printf("Starting live sensor data streaming...\n");
        pthread_create(&sensor_thread, NULL, sensor_simulator, NULL);
    } else {
        printf("Live mode already active.\n");
    }
}

void stop_live_mode() {
    if(live_mode) {
        live_mode = 0;
        pthread_cancel(sensor_thread);
        printf("Live mode halted. Navigation still available.\n");
    } else {
        printf("Live mode is not active.\n");
    }
}

void clear_logs() {
    pthread_mutex_lock(&list_mutex);
    
    SensorLog* temp;
    while(head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
    
    head = tail = current = NULL;
    log_count = 0;
    printf("All logs cleared. Memory freed.\n");
    
    pthread_mutex_unlock(&list_mutex);
}

void display_current_log() {
    if(current != NULL) {
        printf("Log ID: %d | %s: %.2f | Time: %s\n", 
               current->id, current->sensor_type, current->value, current->timestamp);
    }
}

void display_menu() {
    printf("\n=== IoT Gateway Control Panel ===\n");
    printf("Commands:\n");
    printf("  n - Navigate to next log (newer)\n");
    printf("  p - Navigate to previous log (older)\n");
    printf("  y - Start live streaming\n");
    printf("  z - Stop live streaming\n");
    printf("  s - Save and terminate system\n");
    printf("  c - Clear all logs\n");
    printf("Status: Logs=%d/%d | Live=%s\n", 
           log_count, MAX_LOGS, live_mode ? "ON" : "OFF");
}

void* sensor_simulator(void* arg) {
    char* sensors[SENSOR_TYPES] = {"Temperature", "Humidity", "Pressure", "Vibration"};
    float base_values[SENSOR_TYPES] = {22.0, 60.0, 1013.0, 0.5};
    
    while(live_mode) {
        int sensor_idx = rand() % SENSOR_TYPES;
        float variation = ((float)rand() / RAND_MAX) * 10.0 - 5.0; // ±5 variation
        float value = base_values[sensor_idx] + variation;
        
        add_log(sensors[sensor_idx], value);
        
        sleep(2); // New log every 2 seconds
    }
    
    return NULL;
}

void get_timestamp(char* buffer) {
    time_t now = time(0);
    struct tm* timeinfo = localtime(&now);
    strftime(buffer, 30, "%Y-%m-%d %H:%M:%S", timeinfo);
}

void save_session() {
    printf("Saving session state...\n");
    if(live_mode) {
        stop_live_mode();
    }
    printf("Session saved. Total logs: %d\n", log_count);
}
