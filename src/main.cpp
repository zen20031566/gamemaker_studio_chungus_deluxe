#include "GameMakerStudioChungusDeluxe.h"
#include "SplashScreen.h"
#include "ShowcaseScene.h"
#include "MainMenuScene.h"
#include "InfoScene.h"
#include "GameScene.h"

using namespace GMSCD;

int main()
{
	Application app;
	int result = app.init(600, 600, "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"
		"AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA");

	if (result == 1)
	{
		SceneStateMachine::addScene<SplashScreen>();
		SceneStateMachine::addScene<ShowcaseScene>();
		SceneStateMachine::addScene<MainMenuScene>();
		SceneStateMachine::addScene<InfoScene>();
		SceneStateMachine::addScene<GameScene>();
		SceneStateMachine::loadScene("SplashScreen"); 

		std::cout << "main started" << std::endl;
		app.setTargetFrameRate(60); 
		app.run();
		app.cleanup();
	}

}