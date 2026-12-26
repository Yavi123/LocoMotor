EntryScene2 = {
    MainCamera = {
        Camera = {
            background = "0.43529 0.22745 0.20398"
        },
        Transform = {
            position = "0 5 10",
            size = "1 1 1",
            rotation = "-25 0 0"
        },
        Move = {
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
    -- dir_light = {
    --     Transform = {
    --         position = "0 0 0",
    --         size = "1, 1, 1",
    --         rotation = "-90 0 -45"
    --     },
    --     Light = {
    --         type = "dir",
    --         spec = "1 1 0",
    --         diff = "1 1 0"
    --     }
    -- },
    light = {
        Transform = {
            position = "0 10 0",
            size = "1, 1, 1",
            rotation = "-90 0 0"
        },
        Light = {
            type = "spot",
            spec = "0 0 1",
            diff = "0 0 1"
        }
    },
    sp_light = {
        Transform = {
            position = "2 6 0",
            size = "1, 1, 1",
            rotation = "-90 0 -30"
        },
        Light = {
            type = "spot",
            spec = "1 1 0",
            diff = "1 1 0"
        }
    },
    TitleText = {
        UIText = {
            rect_minAnchor = "0.6 0.1",
            rect_maxAnchor = "0.7 0.2",
            rect_upLeft = "0 0",
            rect_downRight = "0 0",
            text = "SUSUSUSUSU",
            font = "PoetsenOne",
            alignment = "c",
            colorTop = "1.0 0.3 00.0067",
            colorBot ="0.2 0.07 00.0067",
            sortingLayer = 2
        }
    },
    FullscreenButton = {
        UIImage = {
            rect_minAnchor = "0.15 0.625",
            rect_maxAnchor = "0.45 0.7",
            rect_upLeft = "10 10",
            rect_downRight = "10 10",
            image = "ButtonNormal",
            sortingLayer = 1
        },
        SelectableReader = {
        },
        AddObject = {
        },
        Selectable = {
            down = "ExitButton",
            up = "NextSceneButton",
            first = ""
        }
    },
    ExitButton = {
        UIImage = {
            rect_minAnchor = "0.15 0.8",
            rect_maxAnchor = "0.45 0.875",
            rect_upLeft = "10 10",
            rect_downRight = "10 10",
            image = "ButtonNormal",
            sortingLayer = 1
        },
        SelectableReader = {
        },
        ChangeScene = {
            path = "./Assets/Scenes/EntryScene.lua",
            name = "EntryScene"
        },
        Selectable = {
            up = "FullscreenButton"
        }
    },
}