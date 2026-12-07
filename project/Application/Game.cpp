#include "Game.h"

#include "TunaEngine.h"

#include <cassert>

void Game::Initialize(Tuna::TunaEngine *engine) {

    // Frameworkの初期化
    TCFramework::Initialize(engine);

    assert(engine_ != nullptr);

    // シーン管理の初期化
    // 最初はタイトルシーンから開始
    sceneManager_.Initialize(engine_, Tuna::IScene::SceneType::kTitle);
}

void Game::Finalize() {

    // シーン管理の終了
    sceneManager_.Finalize();

    // Frameworkの終了
    TCFramework::Finalize();
}

void Game::Update() {

    // 現在のシーンを更新
    sceneManager_.Update(deltaTime_);
}

void Game::Draw() {

    // 現在のシーンを描画
    sceneManager_.Draw();
}