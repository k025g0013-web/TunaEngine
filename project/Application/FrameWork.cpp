#include "FrameWork.h"

#include "TunaEngine.h"

#include <algorithm>
#include <cassert>

#ifdef USE_IMGUI
#include "Manager/ImGuiManager.h"
#endif

void TCFramework::Initialize(Tuna::TunaEngine *engine) {
    assert(engine != nullptr);
    engine_ = engine;

    // フレーム時間の初期化
    previousFrameTime_ = Clock::now();
}

void TCFramework::Finalize() {}

void TCFramework::Update() {}

void TCFramework::UpdateFramework() {

    //=========================================
    // 入力更新
    //=========================================

    engine_->UpdateInput();

    //=========================================
    // オーディオ
    //=========================================

    engine_->GetAudioManager()->ClearFinishedVoices();

    //=========================================
    // DeltaTime
    //=========================================

    const auto currentFrameTime = Clock::now();

    deltaTime_ = std::chrono::duration<float>(
        currentFrameTime - previousFrameTime_
    ).count();

    previousFrameTime_ = currentFrameTime;

    // 極端な時間経過を制限
    deltaTime_ = (std::min)(deltaTime_, 0.1f);
}


void TCFramework::Run(Tuna::TunaEngine *engine) {
    assert(engine != nullptr);

    // 初期化
    Initialize(engine);

    while (engine_->ProcessMessage()) {

        // Framework共通処理
        UpdateFramework();

#ifdef USE_IMGUI
        // ImGuiフレーム開始
        Tuna::ImGuiManager::GetInstance()->BeginFrame();
#endif

        // シーンの更新
        Update();

#ifdef USE_IMGUI
        // ImGuiフレーム終了・描画データ生成
        Tuna::ImGuiManager::GetInstance()->EndFrame();
#endif

        // 描画
        engine_->BeginFrame();
        Draw();
        engine_->EndFrame();

        // 終了判定
        if (IsEndRequest()) {
            break;
        }
    }

    // 終了
    Finalize();
}
