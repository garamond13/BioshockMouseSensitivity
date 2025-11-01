# BioshockMouseSensitivity

Small tool for setting mouse sensitivity and optionaly disabling mouse acceleration in Bioshock game.

It edits %APPDATA%\Bioshock\User.ini by adding  
`|set Engine.PlayerInput MouseAccelThreshold 0.0|set Engine.PlayerInput MouseSmoothingMode 0`  
to lines  
`Aliases[2]=(Command="Axis aBaseY SpeedBase=1.0 Speed=+1200.0|HACK_TriggerEffectEvent PlayerMoved|onRelease HACK_UnTriggerEffectEvent PlayerMoved",Alias=MoveForward)`  
`Aliases[3]=(Command="Axis aBaseY SpeedBase=1.0 Speed=-1200.0|HACK_TriggerEffectEvent PlayerMoved|onRelease HACK_UnTriggerEffectEvent PlayerMoved",Alias=MoveBackward)`  
`Aliases[4]=(Command="Axis aStrafe SpeedBase=1.0 Speed=-1200.0|HACK_TriggerEffectEvent PlayerMoved|onRelease HACK_UnTriggerEffectEvent PlayerMoved",Alias=StrafeLeft)`  
`Aliases[5]=(Command="Axis aStrafe SpeedBase=1.0 Speed=+1200.0|HACK_TriggerEffectEvent PlayerMoved|onRelease HACK_UnTriggerEffectEvent PlayerMoved",Alias=StrafeRight)`  
to disable mouse acceleration, and changing value on lines  
`MouseX=IF_MOUSE_LOOK_ENABLED Count bXAxis | IF_MOUSE_LOOK_ENABLED Axis aMouseX Speed=2500.0`  
`MouseY=IF_MOUSE_LOOK_ENABLED Count bYAxis | IF_MOUSE_LOOK_ENABLED Axis aMouseY Speed=2500.0`  
`[MovementOnly]`  
`MouseX=Count bXAxis | Axis aMouseX Speed=2500.0`  
`MouseY=Count bYAxis | Axis aMouseY Speed=2500.0`  
to set mouse sensitivity.

## Compilation

You can use Visual Studio.