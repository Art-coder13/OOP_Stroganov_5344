#ifndef RENDERER_H
#define RENDERER_H

#include <cstddef>
#include <string>

class Game;

enum class DisplayMode {
	Standard,
	HighlightEnemies,
	HighlightObstacles,
	HighlightStatuses
};

class Renderer {
public:
	Renderer();
	virtual bool loadConfig(const std::string& fileName, std::string& warning);
	void showWelcome(const std::string& notice) const;
	virtual void draw(const Game& game, std::size_t levelNumber,
		const std::string& levelCount) const;
	void showHelp() const;
	virtual void showMessage(const std::string& message) const;
	void switchMode();

protected:
	virtual std::string getSymbol(const std::string& key, const std::string& defaultSymbol) const;
	virtual std::string getCellColor(const std::string& key, const std::string& defaultColor) const;

private:
	DisplayMode currentMode;
	void clearScreen() const;
	void printCell(const std::string& symbol, const std::string& color) const;
	std::string getModeName() const;
};

#endif