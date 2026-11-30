#include "TunaEngine.h"
#include "FrameWork.h"
#include "Game.h"

#include <memory>

int WINAPI WinMain(_In_ HINSTANCE, _In_opt_ HINSTANCE, _In_ LPSTR, _In_ int) {
	auto engine = std::make_unique<Tuna::TunaEngine>();
	engine->Initialize(L"TunaEngine", 1280, 720);

	TCFramework *game = new Game();
	game->Run(engine.get());

	delete game;
	engine->Finalize();
	return 0;
}