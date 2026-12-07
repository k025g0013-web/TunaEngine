#pragma once

#include "IScene.h"

namespace Tuna {
	class TitleScene : public IScene {
	public:
		void Initialize(TunaEngine *engine) override;
		void Finalize() override;
		void Update(float deltaTime) override;
		void Draw() override;

	private:
		TunaEngine *engine_ = nullptr;
	};
}