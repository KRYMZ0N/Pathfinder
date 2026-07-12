#include <iostream>
#include <vector>
#include "Pathfinder.h"
#include "Node.h"

using namespace std;

int main() {
    int mapWidth = 10;
    int mapHeight = 10;
    vector<vector<Node>> grid(mapHeight, vector<Node>(mapWidth));
    for (int y = 0; y < mapHeight; ++y) {
        for (int x = 0; x < mapWidth; ++x) {
            grid[x][y].x = x;
            grid[x][y].y = y;
            grid[x][y].isWalkable = true;
        }
    }
    
    // 2. Set up our Start (Zombie) and End (Player) nodes
    Node* startNode = &grid[1][1]; // Zombie starts at (1, 1)
    Node* endNode = &grid[8][8];   // Player stands at (8, 8)

    // 3. Build a solid vertical wall right down the middle at X = 5
    // Leaving a small gap at the top (Y = 8, 9) so the zombie has to walk around it
    for (int y = 0; y < 8; y++) {
        grid[5][y].isWalkable = false;
    }

    // 4. Run the pathfinding algorithm!
    cout << "Calculating path..." << endl;
    vector<Node*> path = findPath(startNode, endNode, grid, mapWidth, mapHeight);

    // 5. Check if a path was found and print the map visualizer
    if (!path.empty()) {
        cout << "Path Found! Total steps: " << path.size() << "\n" << endl;
        
        // Print the grid row by row from top to bottom
        for (int y = mapHeight - 1; y >= 0; y--) {
            for (int x = 0; x < mapWidth; x++) {
                Node* currentNode = &grid[x][y];
                
                if (currentNode == startNode) {
                    cout << " Z "; // Z = Zombie
                } else if (currentNode == endNode) {
                    cout << " P "; // P = Player
                } else if (!currentNode->isWalkable) {
                    cout << " ■ "; // Block solid wall
                } else {
                    // Check if this specific node is part of the calculated path
                    bool isPath = false;
                    for (Node* pathNode : path) {
                        if (pathNode == currentNode) {
                            isPath = true;
                            break;
                        }
                    }
                    
                    if (isPath) {
                        cout << " o "; // 'o' represents the path steps
                    } else {
                        cout << " . "; // Empty empty ground
                    }
                }
            }
            cout << endl; // Move to the next row
        }
    } else {
        cout << "CRITICAL: No path could be found! Zombie is trapped." << endl;
    }

    return 0;
}