function Move:awake()
end

function Move:update(dt)
    
    local pos = self.gameObject.transform.position
    
    if (Input.Instance:getKey("W")) then
        pos.z = pos.z - (dt / 200)
    end
    if (Input.Instance:getKey("S")) then
        pos.z = pos.z + (dt / 200)
    end
    if (Input.Instance:getKey("A")) then
        pos.x = pos.x - (dt / 200)
    end
    if (Input.Instance:getKey("D")) then
        pos.x = pos.x + (dt / 200)
    end

    self.gameObject.transform.position = pos
end
