// Pathfinder.cpp
#include "Pathfinder.h"
#include <cmath> // abs() requirement for heuristic calculation
#include <algorithm>

using namespace std;

vector<Node*> getNeighbors(Node* currentNode, vector<vector<Node>>& grid, int mapWidth, int mapHeight) {
    vector<Node*> neighbors;

    // Check the four possible directions (up, down, left, right)
    int dx[] = {-1, 1, 0, 0};
    int dy[] = {0, 0, -1, 1};

    for (int i =0; i < 4; i++) {
        int newX = currentNode->x + dx[i];
        int newY = currentNode->y + dy[i];

        // Check if the new position is within the grid bounds
        if (newX >= 0 && newX < mapWidth && newY >= 0 && newY < mapHeight) {
            Node* neighbor = &grid[newY][newX]; // Access the neighbor node
            if (neighbor->isWalkable) { // Only add walkable neighbors
                neighbors.push_back(neighbor);
            }
        }
    }
    return neighbors;
}

float getDistance(Node* a, Node* b) {
    int distX = abs(a->x - b->x);
    int distY = abs(a->y - b->y);
    return distX + distY; // Manhattan distance
}
vector<Node*> findPath(Node* startNode, Node* endNode, vector<vector<Node>>& grid, int mapWidth, int mapHeight) {
    // 1. Initialize the open and closed sets
    vector<Node*> openSet;
    vector<Node*> closedSet;

    openSet.push_back(startNode);

    while (!openSet.empty()) {
        // 2. Find the node in the open set with the lowest fCost
        Node* currentNode = openSet[0];
       int currentIndex = 0;
        for (int i = 1; i < openSet.size(); i++) {
            if (openSet[i]->fCost() < currentNode->fCost() || 
                (openSet[i]->fCost() == currentNode->fCost() && openSet[i]->hCost < currentNode->hCost)) {
                currentNode = openSet[i];
                currentIndex = i;
            }
        }

        // 3. Move the current node from the open set to the closed set
        openSet.erase(openSet.begin() + currentIndex);
        closedSet.push_back(currentNode);

        // 4. Check if we reached the end node
        if (currentNode == endNode) {
            vector<Node*> path;
            while (currentNode != nullptr) {
                path.push_back(currentNode);
                currentNode = currentNode->parent;
            }
            reverse(path.begin(), path.end());
            return path; // Return the found path
        }

        // 5. Get neighbors of the current node
        vector<Node*> neighbors = getNeighbors(currentNode, grid, mapWidth, mapHeight);
        for (Node* neighbor : neighbors) {
            // If neighbor is in closed set, skip it
            if (find(closedSet.begin(), closedSet.end(), neighbor) != closedSet.end()) {
                continue;
            }

            float tentativeGCost = currentNode->gCost + getDistance(currentNode, neighbor);
            bool isInOpenSet = find(openSet.begin(), openSet.end(), neighbor) != openSet.end();

            if (!isInOpenSet || tentativeGCost < neighbor->gCost) {
                neighbor->gCost = tentativeGCost;
                neighbor->hCost = getDistance(neighbor, endNode);
                neighbor->parent = currentNode;

                if (!isInOpenSet) {
                    openSet.push_back(neighbor);
                }
            }
        }  
    }

    return vector<Node*>(); // Return an empty path if no path is found
}