#include "TitleScene.h"
#include "TunaEngine.h"

namespace Tuna {
    void TitleScene::Initialize(TunaEngine *engine) {
        engine_ = engine;
    }

    void TitleScene::Finalize() {
        // 解放処理
        engine_ = nullptr;
    }

    void TitleScene::Update(float deltaTime) {
        if (engine_ == nullptr) {
            return;
        }

        // SPACEキーでゲームシーンへ遷移
        if (engine_->Input().TriggerKey(DIK_SPACE)) {
            RequestSceneChange(SceneType::kGame);
        }

        (void)deltaTime;
    }

    void TitleScene::Draw() {}
}