#include "PipelineManager.h"

#include "PipelineLibrary.h"

#include "Utils/Debug/AssertHelper.h"

namespace Tuna {

    PipelineManager::PipelineManager() = default;
    PipelineManager::~PipelineManager() = default;


    void PipelineManager::Initialize(
        ID3D12Device *device
    ) {
        pipelineLibrary_ =
            std::make_unique<PipelineLibrary>();

        pipelineLibrary_->Initialize(
            device
        );
    }


    const PipelineState *PipelineManager::GetPipeline(PipelineMode mode) const {
        return pipelineLibrary_->GetPipeline(mode);
    }


    PipelineConfig &PipelineManager::GetConfig(PipelineMode mode) {
        return pipelineLibrary_->GetConfig(mode);
    }


    void PipelineManager::RebuildPipeline(PipelineMode mode) {
        pipelineLibrary_->RebuildPipeline(mode);
    }

    void PipelineManager::Bind(
        ID3D12GraphicsCommandList *commandList,
        PipelineMode mode
    ) const {
        AssertHelper::AssertNotNull(commandList, "commandList is null");

        const PipelineState *pipeline =
            pipelineLibrary_->GetPipeline(mode);

        AssertHelper::AssertNotNull(pipeline, "指定されたパイプラインが存在しません");

        // RootSignature
        commandList->SetGraphicsRootSignature(
            pipeline->rootSignature->GetRootSignature()
        );

        // Pipeline State
        commandList->SetPipelineState(
            pipeline->pipeline->GetPipelineState()
        );

        // Primitive Topology
        commandList->IASetPrimitiveTopology(
            D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST
        );
    }
}