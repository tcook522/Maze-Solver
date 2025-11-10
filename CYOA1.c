#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define constants
#define MAX_ROWS 200
#define MAX_COLS 200

// Direction arrays for 4-way movement
int dr[] = {-1, 0, 1, 0}; // Up, Right, Down, Left
int dc[] = {0, 1, 0, -1};
char dir_symbols[] = {'^', '>', 'v', '<'};

// Maze structure
typedef struct {
    char grid[MAX_ROWS][MAX_COLS];
    int rows;
    int cols;
    int start_row, start_col;
    int end_row, end_col;
} Maze;

// Function prototypes
bool readMaze(Maze *maze, const char *filename);
bool solveMaze(Maze *maze);
void writeSolution(Maze *maze, const char *filename);

bool readMaze(Maze *maze, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) return false;
    
    int row = 0, col;
    char line[MAX_COLS + 2]; // +2 for newline and null terminator
    
    while (fgets(line, sizeof(line), file) && row < MAX_ROWS) {
        // Skip empty lines (handles trailing newline at end of file)
        if (line[0] == '\n' || line[0] == '\0') continue;
        
        col = 0;
        while (line[col] != '\0' && line[col] != '\n' && col < MAX_COLS) {
            maze->grid[row][col] = line[col];
            
            // Record start and end positions
            if (line[col] == 'S') {
                maze->start_row = row;
                maze->start_col = col;
            } else if (line[col] == 'E') {
                maze->end_row = row;
                maze->end_col = col;
            }
            
            col++;
        }
        
        // Update maze dimensions
        if (row == 0) maze->cols = col;
        row++;
    }
    
    maze->rows = row;
    fclose(file);
    return true;
}

typedef struct {
    int row, col;
    int parent_row, parent_col;
    int direction; // Direction taken to reach this cell
} Cell;

bool solveMaze(Maze *maze) {
    // Initialize visited array and queue for BFS
    bool visited[MAX_ROWS][MAX_COLS] = {false};
    Cell queue[MAX_ROWS * MAX_COLS];
    int front = 0, rear = 0;
    
    // Mark all cells as unexplored (neither part of solution nor explored)
    for (int i = 0; i < maze->rows; i++) {
        for (int j = 0; j < maze->cols; j++) {
            if (maze->grid[i][j] == ' ') {
                maze->grid[i][j] = ' '; // Keep it as space for now
            }
        }
    }
    
    // Start BFS from S
    queue[rear++] = (Cell){maze->start_row, maze->start_col, -1, -1, -1};
    visited[maze->start_row][maze->start_col] = true;
    
    // BFS loop
    while (front < rear) {
        Cell current = queue[front++];
        
        // Check if we've reached the end
        if (maze->grid[current.row][current.col] == 'E') {
            // Trace back from E to S to find the path
            int r = current.row, c = current.col;
            int pr = current.parent_row, pc = current.parent_col;
            
            // Create an array to store the path
            Cell path[MAX_ROWS * MAX_COLS];
            int path_length = 0;
            
            // Add end position to path (although we won't mark it)
            path[path_length++] = current;
            
            // Trace back to start, adding cells to path
            while (pr != -1 && pc != -1) {
                // Find the cell we came from
                Cell parent;
                for (int i = 0; i < front; i++) {
                    if (queue[i].row == pr && queue[i].col == pc) {
                        parent = queue[i];
                        break;
                    }
                }
                
                // Add to path
                path[path_length++] = parent;
                
                r = pr;
                c = pc;
                pr = parent.parent_row;
                pc = parent.parent_col;
            }
            
            // Now mark the path from S to E
            for (int i = path_length - 1; i > 0; i--) {
                // Current cell
                int curr_r = path[i].row;
                int curr_c = path[i].col;
                
                // Next cell
                int next_r = path[i-1].row;
                int next_c = path[i-1].col;
                
                // Determine direction from current to next
                int direction = -1;
                for (int d = 0; d < 4; d++) {
                    if (curr_r + dr[d] == next_r && curr_c + dc[d] == next_c) {
                        direction = d;
                        break;
                    }
                }
                
                // Mark current cell with correct direction symbol (if not S)
                if (maze->grid[curr_r][curr_c] != 'S') {
                    maze->grid[curr_r][curr_c] = dir_symbols[direction];
                }
            }
            
            // Mark explored but incorrect paths
            for (int i = 0; i < maze->rows; i++) {
                for (int j = 0; j < maze->cols; j++) {
                    if (visited[i][j] && maze->grid[i][j] == ' ') {
                        maze->grid[i][j] = '.';
                    }
                }
            }
            
            return true;
        }
        
        // Try all four directions
        for (int i = 0; i < 4; i++) {
            int new_row = current.row + dr[i];
            int new_col = current.col + dc[i];
            
            // Check if valid move
            if (new_row >= 0 && new_row < maze->rows && 
                new_col >= 0 && new_col < maze->cols &&
                !visited[new_row][new_col] &&
                (maze->grid[new_row][new_col] == ' ' || maze->grid[new_row][new_col] == 'E')) {
                
                visited[new_row][new_col] = true;
                queue[rear++] = (Cell){new_row, new_col, current.row, current.col, i}; // Store the direction we moved in
            }
        }
    }
    
    // No path found
    printf("No paths found from S to E\n");
    return false;
}

void writeSolution(Maze *maze, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) return;
    
    for (int i = 0; i < maze->rows; i++) {
        for (int j = 0; j < maze->cols; j++) {
            fputc(maze->grid[i][j], file);
        }
        fputc('\n', file);
    }
    
    fclose(file);
}

int main(int argc, char *argv[]) {
    // Check if a filename was provided
    if (argc < 2) {
        printf("Error: No input file specified\n");
        return 3;
    }
    
    Maze maze;
    
    // Try to read the maze from the input file
    if (!readMaze(&maze, argv[1])) {
        printf("Error: Could not open file %s\n", argv[1]);
        return 2;
    }
    
    // Try to solve the maze
    bool solved = solveMaze(&maze);
    
    // Write the solution/result to maze.out
    writeSolution(&maze, "maze.out");
    
    // Return appropriate exit code
    return solved ? 0 : 1;
}

