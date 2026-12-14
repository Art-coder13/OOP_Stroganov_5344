#include <exception>
#include <iostream>
#include <string>

#include "CustomRenderer.h"
#include "GameConfig.h"
#include "GameLauncher.h"
#include "InputSystem.h"
#include "Logger.h"
#include "Renderer.h"
#include "SeparateLog.h"
#include "SingleLog.h"

using ActiveRenderer = Renderer;
using ActiveLogPolicy = SingleLog;

int main() {
	try {
		GameConfig gameConfig;
		std::string configWarning;
		bool gameConfigLoaded = gameConfig.loadFromFile("game_config.txt", configWarning);

		InputSystem inputSystemInstance;
		inputSystemInstance.loadConfig("controls.txt");
		if (gameConfigLoaded == false) {
			inputSystemInstance.addConfigWarning(configWarning);
		}

		ActiveRenderer rendererInstance;
		std::string displayWarning;
		if (rendererInstance.loadConfig("display_config.txt", displayWarning) == false) {
			inputSystemInstance.addConfigWarning(displayWarning);
		}

		Logger<ActiveLogPolicy> loggerInstance;
		GameLauncher<ActiveRenderer, Logger<ActiveLogPolicy>> application(
			gameConfig, inputSystemInstance, rendererInstance, loggerInstance);
		application.run();
	} catch (const std::exception& error) {
		std::cerr << "Не удалось запустить игру: " << error.what() << std::endl;
		return 1;
	}
	return 0;
}