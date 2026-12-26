SelectableReader._selectable = nil
SelectableReader._image = nil
SelectableReader._normalImage = "ButtonNormal"
SelectableReader._selectedImage = "ButtonHighlight"

function SelectableReader:awake()
    self._selectable = self.gameObject:getSelectable()
    self._image = self.gameObject:getUIImage()
    self._image:setImage(self._normalImage)
end

function SelectableReader:OnSelect()
    
    self._image:setImage(self._selectedImage)

end

function SelectableReader:OnDeselect()
    
    self._image:setImage(self._normalImage)

end
