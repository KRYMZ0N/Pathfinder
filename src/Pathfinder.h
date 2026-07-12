// This is Pathfinder.h ya silly
#pragma once
#include <vector>
#include "Node.h"

using namespace std;

// Simple Declation of the functions in Pathfinder.cpp
vector<Node*> getNeighbors(Node* currentNode, vector<vector<Node>>& grid, int mapWidth, int mapHeight);

// Future functions for pathfinding algorithms
vector<Node*> findPath(Node* startNode, Node* endNode, vector<vector<Node>>& grid, int mapWidth, int mapHeight);
float getDistance(Node* a, Node* b);

