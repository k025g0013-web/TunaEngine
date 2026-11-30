#include "TunaEngine.h"

namespace Tuna {

    void TunaEngine::Initialize(const std::wstring &title, int32_t width, int32_t height) {
        // COM初期化・ログ
        debugManager_ = std::make_unique<DebugManager>();
        Logger::Initialize();

        // ウィンドウ
        winApp_ = std::make_unique<WinApp>();
        winApp_->Initialize(title.c_str(), width, height);

#ifdef _DEBUG
        debugManager_->EnableDebugLayer();
#endif

        // グラフィックス基盤
        graphics_ = std::make_unique<GraphicsSystem>();
        graphics_->Initialize(winApp_.get(), width, height);

        ID3D12Device *device = graphics_->GetDevice();

        // テクスチャ
        textureManager_ = std::make_unique<TextureManager>();
        textureManager_->Initialize(
            device,
            graphics_->GetDirectXCommon()->GetSRVHeap()
        );

        // オーディオ
        audioManager_ = std::make_unique<AudioManager>();
        audioManager_->Initialize();

        // 入力
        inputManager_ = std::make_unique<InputManager>();
        inputManager_->Initialize(winApp_.get());

        winApp_->SetInputMouse(
            inputManager_->GetMouse()
        );

        // オブジェクト管理
        objects_ = std::make_unique<ObjectSystem>();
        objects_->Initialize(
            device,
            graphics_->GetCommandList(),
            textureManager_.get()
        );
    }

    void TunaEngine::Finalize() {
        if (graphics_) {
            graphics_->WaitForGpu();
        }

        if (objects_) {
            objects_->Finalize();
            objects_.reset();
        }

        if (inputManager_) {
            inputManager_->Finalize();
            inputManager_.reset();
        }

        if (audioManager_) {
            audioManager_->Finalize();
            audioManager_.reset();
        }

        if (textureManager_) {
            textureManager_->Finalize();
            textureManager_.reset();
        }

        if (graphics_) {
            graphics_->Finalize();
            graphics_.reset();
        }

        if (winApp_) {
            winApp_->Finalize();
        }

        Logger::Finalize();

        debugManager_.reset();
    }

    bool TunaEngine::ProcessMessage() {
        return winApp_->ProcessMessage();
    }

    void TunaEngine::BeginFrame() {
        graphics_->BeginFrame();
    }

    void TunaEngine::EndFrame() {

        graphics_->EndFrame();

        if (inputManager_) {
            inputManager_->EndFrame();
        }
    }

    void TunaEngine::UpdateInput() {
        if (inputManager_) {
            inputManager_->Update();
        }
    }

    void TunaEngine::SetPipeline(PipelineMode mode) {
        graphics_->SetPipeline(mode);
    }

    PipelineConfig &TunaEngine::GetPipelineConfig(PipelineMode mode) {
        return graphics_->GetPipelineConfig(mode);
    }

    void TunaEngine::RebuildPipeline(PipelineMode mode) {
        graphics_->RebuildPipeline(mode);
    }

}