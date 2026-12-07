#pragma once

#include "IScene.h"
#include <memory>

namespace Tuna {

    class TunaEngine;

    class SceneManager {
    public:
        SceneManager() = default;
        ~SceneManager() = default;

        void Initialize(TunaEngine *engine, IScene::SceneType initialScene);
        void Finalize();
        void Update(float deltaTime);
        void Draw();

        // シーン切り替え
        void ChangeScene(IScene::SceneType nextScene);

    private:
        // シーン生成
        std::unique_ptr<IScene> CreateScene(IScene::SceneType sceneType);

    private:
        // エンジン
        TunaEngine *engine_ = nullptr;

        // 現在のシーン
        std::unique_ptr<IScene> currentScene_;
    };

}