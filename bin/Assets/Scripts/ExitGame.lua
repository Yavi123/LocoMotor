ExitGame._selectable = nil

function ExitGame:awake()
    self._selectable = self.gameObject:getSelectable()
end

function ExitGame:OnSubmit()
    
        LocoMotor.Quit()

end
