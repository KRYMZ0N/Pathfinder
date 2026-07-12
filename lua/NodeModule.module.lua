-- NodeModule.module.lua
local NodeModule = {}

function NodeModule.new(x, y)
    return {
        x=x,
        y=y,
        isWalkwable = true,
        gCost = 0,
        hCost = 0,
        parent = nil,

        getFCost = function(self)
            return self.gCost + self.hCost
        end
    }
end
return NodeModule