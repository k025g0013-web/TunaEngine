#include "GraphicsSystem.h"

#include "Utils/Debug/AssertHelper.h"

#include "Core/WinApp.h"
#include "Manager/ImGuiManager.h"

namespace Tuna {

    void GraphicsSystem::Initialize(
        WinApp *winApp,
        int32_t width,
        int32_t height
    ) {
        AssertHelper::AssertNotNull(winApp, "winApp is null");
        AssertHelper::Assert(!isInitialized_, "GraphicsSystem is already initialized");

        // DirectX12の描画基盤
        directXCommon_.Initialize(
            winApp,
            static_cast<uint32_t>(width),
            static_cast<uint32_t>(height)
        );

        // パイプライン(デバイスのみに依存)
        pipelineManager_.Initialize(
            directXCommon_.GetDevice()
        );

#ifdef USE_IMGUI
        // ImGui(SRVヒープの0番を使用する。TextureManagerは1番から払い出す)
        DescriptorHeap *srvHeap = directXCommon_.GetSRVHeap();

        ImGuiManager::GetInstance()->Initialize(
            winApp->GetHWND(),
            directXCommon_.GetDevice(),
            directXCommon_.GetRenderOutput()->GetBufferCount(),
            directXCommon_.GetRenderOutput()->GetRTVDesc().Format,
            srvHeap->GetDescriptorHeap(),
            srvHeap->GetCPUDescriptorHandle(0),
            srvHeap->GetGPUDescriptorHandle(0)
        );

        ImGuiIO &io = ImGui::GetIO();
        io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
#endif

        isInitialized_ = true;
    }

    void GraphicsSystem::Finalize() {

        if (!isInitialized_) {
            return;
        }

        // GPUが使用中のリソースを解放しないよう、先に待機する
        WaitForGpu();

#ifdef USE_IMGUI
        ImGuiManager::GetInstance()->Finalize();
#endif

        directXCommon_.Finalize();

        isInitialized_ = false;
    }

    void GraphicsSystem::WaitForGpu() {

        if (!isInitialized_) {
            return;
        }

        directXCommon_.GetFence()->Wait(
            directXCommon_.GetCommandQueue()
        );
    }

    void GraphicsSystem::BeginFrame() {
        directXCommon_.BeginFrame();
    }

    void GraphicsSystem::EndFrame() {

#ifdef USE_IMGUI
        ImGuiManager::GetInstance()->Draw(
            directXCommon_.GetCommandList()
        );
#endif

        directXCommon_.EndFrame();
    }

    void GraphicsSystem::SetPipeline(PipelineMode mode) {
        pipelineManager_.Bind(
            directXCommon_.GetCommandList(),
            mode
        );
    }

    PipelineConfig &GraphicsSystem::GetPipelineConfig(PipelineMode mode) {
        return pipelineManager_.GetConfig(mode);
    }

    void GraphicsSystem::RebuildPipeline(PipelineMode mode) {
        pipelineManager_.RebuildPipeline(mode);
    }

}