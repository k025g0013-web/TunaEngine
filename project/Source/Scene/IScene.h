#pragma once

#include <optional>

namespace Tuna {

    class TunaEngine;

    class IScene {
    public:
        // シーンの種類
        enum class SceneType {
            kTitle,
            kGame,
        };

    private:
        friend class SceneManager;

        // シーン遷移要求の取得
        std::optional<SceneType> TakeSceneChangeRequest() {
            auto result = nextScene_;
            nextScene_.reset();
            return result;
        }

    public:
        virtual ~IScene() = default;

        virtual void Initialize(TunaEngine *engine) = 0;
        virtual void Finalize() = 0;
        virtual void Update(float deltaTime) = 0;
        virtual void Draw() = 0;

    protected:
        // シーン遷移要求
        void RequestSceneChange(SceneType nextScene) {
            nextScene_ = nextScene;
        }

    private:
        // 次のシーン
        std::optional<SceneType> nextScene_;
    };
}