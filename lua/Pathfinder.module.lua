-- Pathfinder.module.lua
local Pathfinder = {}
local NodeModule = require(script.Parent:WaitForChild("NodeModule"))

local function getDistance(nodeA, nodeB)
	local dstX = math.abs(nodeA.x - nodeB.x)
	local dstY = math.abs(nodeA.y - nodeB.y)
	return dstX + dstY
end

local function getNeighbors(currentNode, grid, mapWidth, mapHeight)
	local neighbors = {}

	local dx = {-1, 1, 0, 0}
	local dy = {0, 0, -1, 1}

	for i = 1, 4 do
		local checkX = currentNode.x + dx[i]
		local checkY = currentNode.y + dy[i]

		if checkX >= 1 and checkX <= mapWidth and checkY >= 1 and checkY <= mapHeight then
			local neighbor = grid[checkX][checkY]
			if neighbor.isWalkable then
				table.insert(neighbors, neighbor)
			end
		end
	end
	return neighbors
end

function Pathfinder.findPath(startNode, endNode, grid, mapWidth, mapHeight)
	local openSet = {startNode}
	local closedSet = {}

	while #openSet > 0 do
		local currentNode = openSet[1]
		local currentIndex = 1

		for i = 2, #openSet do
			if openSet[i]:getFCost() < currentNode:getFCost() or
				(openSet[i]:getFCost() == currentNode:getFCost() and openSet[i].hCost < currentNode.hCost) then
				currentNode = openSet[i]
				currentIndex = i
			end
		end

		table.remove(openSet, currentIndex)
		closedSet[currentNode] = true

		if currentNode.x == endNode.x and currentNode.y == endNode.y then
			local path = {}
			local temp = currentNode
			while temp ~= nil do
				table.insert(path, temp)
				temp = temp.parent
			end

			local reversePath = {}
			for i = #path, 1, -1 do
				table.insert(reversePath, path[i])
			end
			return reversePath
		end

		-- Step D: Process Neighbors
		local neighbors = getNeighbors(currentNode, grid, mapWidth, mapHeight)
		for _, neighbor in ipairs(neighbors) do
			if closedSet[neighbor] then continue end

			local newMovementCostToNeighbor = currentNode.gCost + 1

			-- Check if neighbor is already tracked in openSet
			local inOpenSet = false
			for _, openNode in ipairs(openSet) do
				if openNode == neighbor then
					inOpenSet = true
					break
				end
			end

			if not inOpenSet or newMovementCostToNeighbor < neighbor.gCost then
				neighbor.gCost = newMovementCostToNeighbor
				neighbor.hCost = getDistance(neighbor, endNode)
				neighbor.parent = currentNode

				if not inOpenSet then
					table.insert(openSet, neighbor)
				end
			end
		end -- This end closes the neighbor loop
	end -- This end closes the while loop! (Moved below the neighbor loop)

	return nil -- This safety net is now outside the loop where it belongs
end

return Pathfinder



      