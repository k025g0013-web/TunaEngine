#pragma once
#include <chrono>

namespace Tuna {
	class TunaEngine;
}

class TCFramework {
public:
	virtual ~TCFramework() = default;

	virtual void Initialize(Tuna::TunaEngine *engine);
	virtual void Finalize();
	virtual void Update();
	virtual void Draw() = 0;

	virtual bool IsEndRequest() {
		return endRequest_;
	}


	void Run(Tuna::TunaEngine *engine);

protected:
	// エンジン
	Tuna::TunaEngine *engine_ = nullptr;

	// DeltaTime
	using Clock = std::chrono::steady_clock;

	Clock::time_point previousFrameTime_{};
	float deltaTime_ = 0.0f;

private:
	// Framework共通の更新処理
	void UpdateFramework();

	bool endRequest_ = false;
};