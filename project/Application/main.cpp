#include "TunaEngine.h"
#include "FrameWork.h"
#include "Game.h"

#include <memory>

int WINAPI WinMain(_In_ HINSTANCE, _In_opt_ HINSTANCE, _In_ LPSTR, _In_ int) {
	Tuna::TunaEngine engine;
	engine.Initialize(L"TunaEngine", 1280, 720);

	std::unique_ptr<TCFramework> game = std::make_unique<Game>();
	game->Run(&engine);

	engine.Finalize();

	return 0;
}