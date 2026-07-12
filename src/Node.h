// This is Node.h
#pragma once
#ifndef NODE_H
#define NODE_H

struct Node {
    int x, y;
    bool isWalkable = true;
    float gCost = 0; // Distance from the starting node
    float hCost = 0; // Heuristic - distance from the end node
    float fCost() {
        return gCost + hCost;
    }
    Node* parent = nullptr;
    
};

#endif // NODE_H