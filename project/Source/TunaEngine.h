#pragma once

#include <cstdint>
#include <memory>
#include <string>

// === Core ===
#include "Core/WinApp.h"
#include "Utils/Debug/Logger.h"
#include "Manager/DebugManager.h"

// === Systems ===
#include "Graphics/GraphicsSystem.h"
#include "Object/ObjectSystem.h"

// === Resources / Audio / Input ===
#include "Graphics/Resource/TextureManager.h"
#include "Audio/AudioManager.h"
#include "Input/InputManager.h"

namespace Tuna {

    /// <summary>
    /// TunaEngine全体を管理するエンジンクラス
    /// </summary>
    /// <remarks>
    /// 各サブシステムの生成順・破棄順を管理し、窓口を提供する。
    /// </remarks>
    class TunaEngine {
    public:
        void Initialize(
            const std::wstring &title,
            int32_t width,
            int32_t height
        );

        void Finalize();

        void BeginFrame();
        void EndFrame();

        bool ProcessMessage();
        void UpdateInput();

        // 描画パイプライン(GraphicsSystemへ委譲)
        void SetPipeline(PipelineMode mode);
        PipelineConfig &GetPipelineConfig(PipelineMode mode);
        void RebuildPipeline(PipelineMode mode);

        // サブシステム
        GraphicsSystem *GetGraphics() const { return graphics_.get(); }
        ObjectSystem *GetObjects() const { return objects_.get(); }

        // 既存コードとの互換用の窓口
        WinApp *GetWinApp() const { return winApp_.get(); }

        DirectXCommon *GetDirectXCommon() const {
            return graphics_->GetDirectXCommon();
        }

        ID3D12Device *GetDevice() const {
            return graphics_->GetDevice();
        }

        ID3D12GraphicsCommandList *GetCommandList() const {
            return graphics_->GetCommandList();
        }

        PipelineManager *GetPipelineManager() const {
            return graphics_->GetPipelineManager();
        }

        TextureManager *GetTextureManager() const { return textureManager_.get(); }
        AudioManager *GetAudioManager() const { return audioManager_.get(); }

        InputManager &Input() { return *inputManager_; }
        const InputManager &Input() const { return *inputManager_; }

        PrimitiveManager *GetPrimitiveManager() const {
            return objects_->GetPrimitiveManager();
        }

        ModelManager *GetModelManager() const {
            return objects_->GetModelManager();
        }

        SpriteManager *GetSpriteManager() const {
            return objects_->GetSpriteManager();
        }

    public:
        TunaEngine() = default;
        ~TunaEngine() = default;

        TunaEngine(const TunaEngine &) = delete;
        TunaEngine &operator=(const TunaEngine &) = delete;

    private:
        std::unique_ptr<DebugManager> debugManager_;
        std::unique_ptr<WinApp> winApp_;

        std::unique_ptr<GraphicsSystem> graphics_;

        std::unique_ptr<TextureManager> textureManager_;
        std::unique_ptr<AudioManager> audioManager_;
        std::unique_ptr<InputManager> inputManager_;

        std::unique_ptr<ObjectSystem> objects_;
    };

}