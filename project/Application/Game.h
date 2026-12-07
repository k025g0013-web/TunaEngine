#pragma once

#include "FrameWork.h"
#include "Scene/SceneManager.h"

class Game : public TCFramework {
public:
    void Initialize(Tuna::TunaEngine *engine) override;
    void Finalize() override;
    void Update() override;
    void Draw() override;

private:
    // シーン管理
    Tuna::SceneManager sceneManager_;
};