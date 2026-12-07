#include "SceneManager.h"

#include "TunaEngine.h"

#include "TitleScene.h"
#include "GameScene.h"

#include <cassert>
#include <utility>

namespace Tuna {

    void SceneManager::Initialize(
        TunaEngine *engine,
        IScene::SceneType initialScene
    ) {
        assert(engine != nullptr);

        engine_ = engine;

        // 最初のシーンを生成
        ChangeScene(initialScene);
    }

    void SceneManager::Finalize() {

        if (currentScene_) {
            currentScene_->Finalize();
            currentScene_.reset();
        }

        engine_ = nullptr;
    }

    void SceneManager::Update(float deltaTime) {

        if (!currentScene_) {
            return;
        }

        // 現在のシーンを更新
        currentScene_->Update(deltaTime);

        // シーン遷移要求を取得
        auto nextScene = currentScene_->TakeSceneChangeRequest();

        // 遷移要求があれば切り替える
        if (nextScene.has_value()) {
            ChangeScene(nextScene.value());
        }
    }

    void SceneManager::Draw() {

        if (!currentScene_) {
            return;
        }

        // 現在のシーンを描画
        currentScene_->Draw();
    }

    void SceneManager::ChangeScene(
        IScene::SceneType nextScene
    ) {

        // 次のシーンを生成
        std::unique_ptr<IScene> newScene = CreateScene(nextScene);

        if (!newScene) {
            assert(false && "Failed to create scene");
            return;
        }

        // 現在のシーンを終了
        if (currentScene_) {
            currentScene_->Finalize();
            currentScene_.reset();
        }

        // 新しいシーンを設定
        currentScene_ = std::move(newScene);

        // 新しいシーンを初期化
        currentScene_->Initialize(engine_);
    }

    std::unique_ptr<IScene> SceneManager::CreateScene(
        IScene::SceneType sceneType
    ) {

        switch (sceneType) {

        case IScene::SceneType::kTitle:
            return std::make_unique<TitleScene>();

        case IScene::SceneType::kGame:
            return std::make_unique<GameScene>();

        default:
            assert(false && "Unknown SceneType");
            return nullptr;
        }
    }

}