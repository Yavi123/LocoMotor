EntryScene = {
    MainCamera = {
        Camera = {
            background = "0.80392 0.82745 0.83529"
        },
        Transform = {
            position = "0 5 10",
            size = "1 1 1",
            rotation = "-30 0 0"
        }

    },
    LogoImage =
    {
        UIImage = {
            rect_minAnchor = "0.1 0.1",
            rect_maxAnchor = "0.3 0.3",
            rect_upLeft = "0 0",
            rect_downRight = "0 10",
            image = "MaterialLogo",
            sortingLayer = -1
        }
    },
    Floor = {
        Transform = {
            position = "0 -3 0",
            size = "20 1 20",
            rotation = "0 0 0"
        },
        MeshRenderer = {
            mesh = "DebugCube.mesh",
            material = "DebugCube"
        }
    },
    Creature = {
        Transform = {
            position = "0 1 0",
            size = "1 1 1",
            rotation = "10 30 30"
        },
        MeshRenderer = {
            mesh = "ConemanMesh.mesh",
            material = "RedCharacter"
        }
    },
    light = {
        Transform = {
            position = "-1 2 1",
            size = "1, 1, 1",
            rotation = "0 -0 0"
        },
        Light = {
            type = "point",
            spec = "1 1 1",
            diff = "1 1 1"
        }
    },
    TitleText = {
        UIText = {
            rect_minAnchor = "0.6 0.1",
            rect_maxAnchor = "0.7 0.2",
            rect_upLeft = "0 0",
            rect_downRight = "0 0",
            text = "Hola",
            font = "PoetsenOne",
            alignment = "c",
            colorTop = "1.0 0.3 00.0067",
            colorBot ="0.2 0.07 00.0067",
            sortingLayer = 2
        }
    },
    FullscreenButton = {
        UIImage = {
            rect_minAnchor = "0.35 0.625",
            rect_maxAnchor = "0.65 0.7",
            rect_upLeft = "10 10",
            rect_downRight = "10 10",
            image = "ButtonNormal",
            sortingLayer = 1
        },
        SelectableReader = {
        },
        SetFullscreen = {
        },
        Selectable = {
            down = "ExitButton",
            up = "NextSceneButton",
            first = ""
        }
    },
    ExitButton = {
        UIImage = {
            rect_minAnchor = "0.35 0.8",
            rect_maxAnchor = "0.65 0.875",
            rect_upLeft = "10 10",
            rect_downRight = "10 10",
            image = "ButtonNormal",
            sortingLayer = 1
        },
        SelectableReader = {
        },
        ExitGame = {
        },
        Selectable = {
            up = "FullscreenButton"
        }
    },
}