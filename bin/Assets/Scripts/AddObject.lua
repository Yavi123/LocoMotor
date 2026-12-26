function AddObject:OnSubmit()
    
    local gObj = SceneManager.Instance.activeScene:addGameObject("Added")
    local me = gObj:addMeshRenderer()
    me:setMesh("DebugCube.mesh")
    SceneManager.Instance:changeScene("EntryScene")

end
function AddObject:OnCancel()
    
    SceneManager.Instance.activeScene:removeGameObject("Added")

end
