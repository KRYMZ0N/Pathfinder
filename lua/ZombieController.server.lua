-- ZombieController.server.lua
local ReplicatedStorage = game:GetService("ReplicatedStorage")
local Workspace = game:GetService("Workspace")

local NodeModule = require(ReplicatedStorage:WaitForChild("NodeModule"))
local Pathfinder = require(ReplicatedStorage:WaitForChild("Pathfinder"))

local MAP_SIZE = 10
local NODE_SIZE = 4 -- Assuming each node is 4x4 studs

local grid = {}
local physicalParts = {}

local folder = Instance.new("Folder")
folder.Name = "PathGrid"
folder.Parent = Workspace

for x = 1, MAP_SIZE do
    grid[x] = {}
    physicalParts[x] = {}
    for y = 1, MAP_SIZE do
        local node = NodeModule.new(x, y)
        grid[x][y] = node

        local part = Instance.new("Part")
        part.Size = Vector3.new(NODE_SIZE, 1, NODE_SIZE)
        part.Position = Vector3.new(x * NODE_SIZE, 0, y * NODE_SIZE)
        part.Anchored = true
        part.Parent = folder

        physicalParts[x][y] = part
    end
end

local startNode = grid[3][3]
local endNode = grid[8][8]

physicalParts[3][3].BrickColor = BrickColor.new("Bright blue")
physicalParts[8][8].BrickColor = BrickColor.new("Bright red")

for y = 1, 4 do
    grid[6][y].isWalkable = false
    physicalParts[6][y].BrickColor = BrickColor.new("Really black")
    physicalParts[6][y].Size = Vector3.new(NODE_SIZE, 4, NODE_SIZE)
end

local path = Pathfinder.findPath(startNode, endNode, grid, MAP_SIZE, MAP_SIZE)

if path then
    for _, node in ipairs(path) do
        if node ~= startNode and node ~= endNode then
            local part = physicalParts[node.x][node.y]
            part.BrickColor = BrickColor.new("Lime green")
            part.Material = Enum.Material.Neon
        end
    end
else
    warn("No path found from start to end.")
end