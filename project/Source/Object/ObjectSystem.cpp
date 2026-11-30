#include "ObjectSystem.h"

#include "Utils/Debug/AssertHelper.h"

namespace Tuna {

    void ObjectSystem::Initialize(
        ID3D12Device *device,
        ID3D12GraphicsCommandList *commandList,
        TextureManager *textureManager
    ) {
        AssertHelper::AssertNotNull(device, "device is null");
        AssertHelper::AssertNotNull(commandList, "commandList is null");
        AssertHelper::AssertNotNull(textureManager, "textureManager is null");

        primitiveManager_ = std::make_unique<PrimitiveManager>();
        primitiveManager_->Initialize(device, commandList);

        modelManager_ = std::make_unique<ModelManager>();
        modelManager_->Initialize(device, textureManager);

        spriteManager_ = std::make_unique<SpriteManager>();
        spriteManager_->Initialize(device);
    }

    void ObjectSystem::Finalize() {
        // 今まで呼ばれていなかったModelManagerの終了処理
        if (modelManager_) {
            modelManager_->Finalize();
        }

        // 作成と逆順に破棄する
        spriteManager_.reset();
        modelManager_.reset();
        primitiveManager_.reset();
    }

    void ObjectSystem::Update3D(CameraManager *camera) {
        primitiveManager_->Update(camera);
        modelManager_->Update(camera);
    }

    void ObjectSystem::Draw3D(ID3D12GraphicsCommandList *commandList) {
        primitiveManager_->Draw(commandList);
        modelManager_->Draw(commandList);
    }

    void ObjectSystem::Update2D(uint32_t windowWidth, uint32_t windowHeight) {
        spriteManager_->Update(windowWidth, windowHeight);
    }

    void ObjectSystem::Draw2D(ID3D12GraphicsCommandList *commandList) {
        spriteManager_->Draw(commandList);
    }
}