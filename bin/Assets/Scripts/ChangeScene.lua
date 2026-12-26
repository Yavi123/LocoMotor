ChangeScene._newScene = ""
ChangeScene._newSceneName = ""

function ChangeScene:setParameters(params) 
    for name, param in pairs(params) do

        if name == "path" then 
            self._newScene = param
        else 
            self._newSceneName = param
        end
    end 
end

function ChangeScene:awake()
    
    SceneManager.Instance:loadScene(self._newScene, self._newSceneName)

end

function ChangeScene:OnSubmit()
    
    SceneManager.Instance:changeScene(self._newSceneName)

end
