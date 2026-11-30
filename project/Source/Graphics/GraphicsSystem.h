#pragma once

#include <cstdint>
#include <d3d12.h>

#include "Graphics/DirectXCommon.h"
#include "Graphics/Pipeline/PipelineManager.h"

namespace Tuna {

    class WinApp;

    /// <summary>
    /// 描画に必要なGPU側の基盤(DirectX・パイプライン・ImGui)をまとめるクラス
    /// </summary>
    class GraphicsSystem {
    public:
        /// <summary>
        /// DirectX、パイプライン、ImGuiを順に初期化する
        /// </summary>
        void Initialize(WinApp *winApp, int32_t width, int32_t height);

        /// <summary>
        /// GPU完了待ちを行った上で、ImGui・DirectXを終了する
        /// </summary>
        void Finalize();

        /// <summary>
        /// GPUの処理がすべて終わるまで待機する
        /// </summary>
        void WaitForGpu();

        /// <summary>
        /// フレーム開始処理
        /// </summary>
        void BeginFrame();

        /// <summary>
        /// フレーム終了処理(ImGuiの描画 → DirectXの終了処理)
        /// </summary>
        void EndFrame();

        /// <summary>
        /// 描画パイプラインを設定する
        /// </summary>
        void SetPipeline(PipelineMode mode);

        PipelineConfig &GetPipelineConfig(PipelineMode mode);

        void RebuildPipeline(PipelineMode mode);

        DirectXCommon *GetDirectXCommon() {
            return &directXCommon_;
        }

        PipelineManager *GetPipelineManager() {
            return &pipelineManager_;
        }

        ID3D12Device *GetDevice() const {
            return directXCommon_.GetDevice();
        }

        ID3D12GraphicsCommandList *GetCommandList() const {
            return directXCommon_.GetCommandList();
        }

    private:
        // 宣言順の逆順で破棄される(パイプライン → DirectX)
        DirectXCommon directXCommon_;
        PipelineManager pipelineManager_;

        bool isInitialized_ = false;
    };

}