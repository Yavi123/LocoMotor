SetFullscreen._selectable = nil

function SetFullscreen:awake()
    self._selectable = self.gameObject:getSelectable()
end

function SetFullscreen:OnSubmit()
    
    Graphics.Instance.fullscreen = not Graphics.Instance.fullscreen

end
