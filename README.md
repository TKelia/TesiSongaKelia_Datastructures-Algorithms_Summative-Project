# Data Structures Assignment - IoT Systems

My solutions for the 5 programming questions about data structures in IoT/embedded systems.

## What's in here

- **Question1_IoT_Gateway/**: The doubly linked list one - sensor logging system
- **Question2_Access_Control/**: Binary search tree for access control stuff
- **Question3_Device_Mapping/**: Graph thing for mapping device connections  
- **Question4_Route_Optimization/**: Shortest path with Dijkstra for emergency routes
- **Question5_File_Compression/**: Huffman coding for compressing files

## How to run the programs

Just go into any folder and compile with gcc, then run it:

```bash
cd Question1_IoT_Gateway
gcc -Wall -pthread -o iot_gateway iot_gateway.c
./iot_gateway
```

## What I implemented

### Question 1: IoT Gateway thing
- Got the doubly linked list working both ways
- Made live sensor streaming with threads (took me a while to figure out)
- Memory limit of 20 logs like they asked
- Used mutex for thread safety
- All the commands work: n, p, y, z, s, c

### Question 2: Access Control
- Binary search tree with 40 names
- Checks for exact matches
- Added spell checking with Levenshtein distance (found this algorithm online)
- Logs weird names to a file
- Case sensitive like they wanted

### Question 3: Device Mapping
- Made a directed graph with adjacency list and matrix
- Can query devices and see connections
- Shows the matrix properly
- Handles bad device IDs
- All 8 devices from D001 to D008

### Question 4: Emergency Routes
- Implemented Dijkstra's algorithm (this was hard!)
- Roads go both ways
- Shows shortest path and time
- Works for all the locations they gave us

### Question 5: File Compression
- Huffman coding for compression
- Can compress and decompress files
- Shows how much space you save
- Checks that the files match after decompressing

## Other files

- **COMPILATION_GUIDE.md**: How to compile and test everything
- **Makefiles**: Made these to make compiling easier
- **Comments in code**: Tried to explain what I was doing

## What you need

- GCC compiler 
- pthread library (for the first question with threads)
- Standard C stuff
- Should work on Windows or Linux

## Testing

All programs have menus so you can test them easily. I put in sample data and tried to handle errors when people type wrong stuff.

Check the COMPILATION_GUIDE.md file for more details on testing.

## Notes

Some of these were really challenging, especially the Dijkstra algorithm and getting the threading to work properly. The Huffman coding took me forever to debug but I think it works now.

Tesi  
October 2025
