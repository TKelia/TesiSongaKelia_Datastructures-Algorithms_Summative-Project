# How to Compile and Test Everything

## What you need first
- GCC compiler (should be installed already)
- Windows PowerShell or Command Prompt
- Make utility if you want to use the Makefiles I made

## Question 1: IoT Gateway (Doubly Linked List)

### How to compile
```bash
cd Question1_IoT_Gateway
gcc -Wall -pthread -o iot_gateway iot_gateway.c
```

### How to test it
```bash
./iot_gateway
```

**Commands to try:**
- `n` - Go to next log
- `p` - Go to previous log  
- `y` - Start the live streaming thing
- `z` - Stop live streaming
- `c` - Clear all logs
- `s` - Save and quit

**What should happen:**
- Starts with some test logs
- Live mode adds new sensor data every 2 seconds
- You can still navigate while live mode is running
- Only keeps 20 logs max (removes old ones)

## Question 2: Smart Access Control (Binary Search Tree)

### Compilation
```bash
cd Question2_Access_Control
gcc -Wall -o access_control access_control.c
```

### Testing
```bash
./access_control
```

**Test Cases:**
- Exact match: `Johnson`, `Smith`, `Williams`
- Typo detection: `Jonson` → suggests `Johnson`
- Unrecognized: `XYZ123` → logs for review
- Case sensitivity: `johnson` vs `Johnson`

**Expected Behavior:**
- 40 authorized names loaded into BST
- Exact matches grant access
- Similar names suggested for typos
- Unrecognized names logged to file

## Question 3: Device Communication Mapping (Directed Graph)

### Compilation
```bash
cd Question3_Device_Mapping
gcc -Wall -o device_mapping device_mapping.c
```

### Testing
```bash
./device_mapping
```

**Test Queries:**
- `q` then `D001` - Shows outgoing connections
- `q` then `D005` - Shows incoming/outgoing
- `m` - Display adjacency matrix
- `a` - Show all connections

**Expected Behavior:**
- 8 devices loaded (D001-D008)
- Accurate adjacency matrix
- Query shows incoming/outgoing connections
- Handles invalid device IDs gracefully

## Question 4: Emergency Route Optimization (Dijkstra's Algorithm)

### Compilation
```bash
cd Question4_Route_Optimization
gcc -Wall -o route_optimization route_optimization.c
```

### Testing
```bash
./route_optimization
```

**Test Routes:**
- From `Dispatch_Center` → 35 min via Sector_D
- From `Sector_A` → 13 min via Sector_B→Junction_C→Sector_E
- From `Sector_B` → 13 min via Junction_C→Sector_E
- From `Junction_C` → 10 min via Sector_E

**Expected Behavior:**
- Calculates shortest path using Dijkstra
- Shows complete route with travel time
- Handles invalid starting locations
- Displays road network overview

## Question 5: Hospital File Compression (Huffman Coding)

### Compilation
```bash
cd Question5_File_Compression
gcc -Wall -o huffman_compression huffman_compression.c
```

### Testing
```bash
./huffman_compression
```

**Test Sequence:**
1. Option 1: Create sample patient record
2. Option 4: Run complete demo
3. Verify files created:
   - `patient_record.txt` (original)
   - `compressed.txt` (compressed)
   - `decompressed.txt` (decompressed)

**Expected Behavior:**
- Generates Huffman codes for characters
- Creates compressed file
- Verifies lossless compression
- Reports compression ratio and space saved

## Using Makefiles (Alternative)

Each directory contains a Makefile for easier compilation:

```bash
cd QuestionX_Directory
make
./program_name
make clean  # Remove compiled files
```

## Troubleshooting

### Common Issues:
1. **pthread errors (Question 1)**: Ensure `-pthread` flag is used
2. **File not found**: Check working directory and file paths
3. **Permission denied**: Ensure write permissions for log files
4. **Compilation errors**: Verify GCC is installed and in PATH

### Windows-specific:
- Use PowerShell or Command Prompt
- Replace `./program` with `program.exe`
- Install MinGW or use WSL for better compatibility

## Performance Notes

- **Question 1**: Handles up to 20 concurrent logs efficiently
- **Question 2**: BST search is O(log n) for balanced tree
- **Question 3**: Adjacency matrix is O(V²) space complexity
- **Question 4**: Dijkstra's algorithm is O(V²) time complexity
- **Question 5**: Huffman coding is O(n log n) for tree construction

## Memory Management

All programs properly:
- Free allocated memory
- Handle file operations safely
- Prevent memory leaks
- Use appropriate data structures for memory constraints
