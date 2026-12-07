#pragma once

#include "IScene.h"

#include "RenderCore/Camera/CameraManager.h"
#include "RenderCore/Lighting.h"
#include "Manager/ParticleManager.h"

#include "Object/ObjectSystem.h"
#include "Object/Particle/BillboardMode.h"
#include "Object/Particle/Field/ParticleField.h"

#include <vector>

namespace Tuna {
	class GameScene : public IScene {
	public:
		void Initialize(TunaEngine *engine) override;
		void Finalize() override;
		void Update(float deltaTime) override;
		void Draw() override;

	private:
		// パーティクル生成
		void EmitParticles(float deltaTime);

#ifdef USE_IMGUI
		void DrawImGui();
#endif

    private:
        TunaEngine *engine_ = nullptr;

        // エンジンから取得するマネージャ
        PrimitiveManager *primitiveManager_ = nullptr;
        ModelManager *modelManager_ = nullptr;
        SpriteManager *spriteManager_ = nullptr;

        // ゲームシーン専用マネージャ
        ParticleManager particleManager_;
        Lighting lighting_;
        CameraManager camera_;

        // カメラ
        Transform cameraTransform_{
            .scale = {1.0f, 1.0f, 1.0f},
            .rotate = {0.3f, 0.0f, 0.0f},
            .translate = {0.0f, 1.5f, -5.0f}
        };

        // パーティクルフィールド
        std::vector<ParticleField> particleFields_;

        // エミッター設定
        Vector3 emitterPosition_{};

        BillboardMode emitterBillboardMode_ =
            BillboardMode::Full;

        enum class ParticleType {
            Normal,
            Fire,
        };

        ParticleType emitterParticleType_ = ParticleType::Normal;

        static constexpr float kEmitInterval = 0.5f;
        static constexpr int kEmitCount = 10;

        float emitTimer_ = 0.0f;
        bool isEmitterActive_ = true;

        // 描画設定
        static constexpr int kClientWidth = 1280;
        static constexpr int kClientHeight = 720;
        static constexpr UINT kLightRegisterIndex = 3;
	};
}