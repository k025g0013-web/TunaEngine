#pragma once

#include <cstdint>
#include <d3d12.h>
#include <memory>

#include "Manager/PrimitiveManager.h"
#include "Manager/ModelManager.h"
#include "Manager/SpriteManager.h"

namespace Tuna {

    class CameraManager;
    class TextureManager;

    /// <summary>
    /// 画面に表示するオブジェクト(Primitive・Model・Sprite)の管理をまとめるクラス
    /// </summary>
    /// <remarks>
    /// パイプラインやライトの設定は行わない(Graphicsへは依存しない)。
    /// </remarks>
    class ObjectSystem {
    public:
        void Initialize(
            ID3D12Device *device,
            ID3D12GraphicsCommandList *commandList,
            TextureManager *textureManager
        );

        void Finalize();

        // 3Dオブジェクト(Primitive・Model)
        void Update3D(CameraManager *camera);
        void Draw3D(ID3D12GraphicsCommandList *commandList);

        // 2Dオブジェクト(Sprite)
        void Update2D(uint32_t windowWidth, uint32_t windowHeight);
        void Draw2D(ID3D12GraphicsCommandList *commandList);

        PrimitiveManager *GetPrimitiveManager() const {
            return primitiveManager_.get();
        }

        ModelManager *GetModelManager() const {
            return modelManager_.get();
        }

        SpriteManager *GetSpriteManager() const {
            return spriteManager_.get();
        }

    private:
        std::unique_ptr<PrimitiveManager> primitiveManager_;
        std::unique_ptr<ModelManager> modelManager_;
        std::unique_ptr<SpriteManager> spriteManager_;
    };
}