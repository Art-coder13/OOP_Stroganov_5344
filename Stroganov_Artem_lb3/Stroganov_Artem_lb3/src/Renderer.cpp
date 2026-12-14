#include "Renderer.h"

#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

#include "Game.h"
#include "Inventory.h"

Renderer::Renderer() : currentMode(DisplayMode::Standard) {}

bool Renderer::loadConfig(const std::string&, std::string& warning) {
	warning.clear();
	return true;
}

void Renderer::showWelcome(const std::string& notice) const {
	clearScreen();
	std::cout << "==============================================\n";
	std::cout << "              🤖 ROBOT FIGHT 🤖\n";
	std::cout << "         by Artyom Stroganov 5344\n";
	std::cout << "==============================================\n\n";
	std::cout << "Цель: Найди и уничтожь всех вражеских роботов.\n";
	std::cout << "При столкновении с врагом ты наносишь урон, с союзником — лечишься.\n";
	std::cout << "Чтобы пройти уровень, нужно уничтожить всех врагов.\n\n";
	std::cout << "В главном меню можно начать новую игру, загрузить сохранение или выйти.\n";
	std::cout << "Управление во время игры: W/A/S/D — движение, E — ждать, F — способность, I — предмет.\n";
	std::cout << "V — режим отображения, H — помощь, K — сохранить игру, L — загрузить игру, M — главное меню.\n";
	if (!notice.empty()) std::cout << "\n" << notice << "\n";
	std::cout << "\n";
}

void Renderer::draw(const Game& game, std::size_t levelNumber,
	const std::string& levelCount) const {
	clearScreen();
	const GameField& field = game.getField();
	const Robot& player = game.getPlayer();
	int mapWidth = field.getWidth();
	int mapHeight = field.getHeight();

	std::cout << "==============================================\n";
	std::cout << "              🤖 ROBOT FIGHT 🤖\n";
	std::cout << "Ход: " << game.getTurnNumber()
		<< " | Ранг: " << player.getRank()
		<< " | Опыт: " << player.getExperience()
		<< "/" << player.getExperienceForNextRank()
		<< " | Уровень: " << levelNumber << " из " << levelCount << "\n";
	std::cout << "Здоровье: " << player.getHealth() << "/" << player.getMaxHealth()
		<< " | Энергия: " << player.getEnergy() << "/" << player.getMaxEnergy()
		<< " | Атака: " << player.getAttack()
		<< " | Скорость: " << player.getSpeed()
		<< " | Обзор: " << player.getVisibilityRange() << "\n";
	std::cout << "Режим карты: " << getModeName() << "\n\n";

	std::cout << "   ";
	for (int x = 0; x < mapWidth; ++x) std::cout << std::setw(2) << x;
	std::cout << '\n';

	const auto& robotsList = game.getRobots();
	for (int y = 0; y < mapHeight; ++y) {
		std::cout << std::setw(2) << y << " ";
		for (int x = 0; x < mapWidth; ++x) {
			Position position{x, y};
			std::string symbol = getSymbol("unknown.symbol", "⬛");
			std::string color;
			bool visible = game.isVisible(position);
			const Cell& cell = field.getCell(position);

			if (visible) {
				bool robotFound = false;
				for (const auto& robotPointer : robotsList) {
					Robot* currentRobot = robotPointer.get();
					if (!currentRobot->isAlive() || currentRobot->getPosition() != position) continue;
					if (currentRobot == &player) {
						symbol = getSymbol("player.symbol", "🤖");
						color = getCellColor("player.color", "");
					} else if (currentRobot->getFaction() == Robot::Faction::Ally) {
						symbol = getSymbol("ally.symbol", "👽");
						color = getCellColor("ally.color", "");
					} else {
						symbol = getSymbol("enemy.symbol", "👾");
						color = getCellColor("enemy.color", "");
					}
					robotFound = true;
					if (currentMode == DisplayMode::HighlightEnemies &&
						currentRobot->getFaction() == Robot::Faction::Enemy) {
						color = getCellColor("enemy.highlight.color", "\033[1;41m");
					}
					break;
				}

				if (!robotFound) {
					if (game.getFactory().contains(position)) {
						symbol = getSymbol("factory.symbol", "🏭");
						color = getCellColor("factory.color", "");
					} else if (!cell.isPassable()) {
						symbol = getSymbol("wall.symbol", "🧱");
						color = getCellColor("wall.color", "");
					} else if (cell.getMovementCost() >= 3) {
						symbol = getSymbol("swamp.symbol", "🟫");
						color = getCellColor("swamp.color", "");
					} else if (cell.getMovementCost() == 2) {
						symbol = getSymbol("forest.symbol", "🌲");
						color = getCellColor("forest.color", "");
					} else {
						symbol = getSymbol("ground.symbol", "🟩");
						color = getCellColor("ground.color", "");
					}
				}
				if (currentMode == DisplayMode::HighlightObstacles && !cell.isPassable()) color = getCellColor("wall.highlight.color", "\033[1;41m");
				if (currentMode == DisplayMode::HighlightStatuses && cell.hasStatuses() &&
					!game.getFactory().contains(position)) color = getCellColor("status.highlight.color", "\033[1;44m");
			} else {
				bool factoryWasFound = game.isFactoryDiscovered() && game.getFactory().contains(position);
				if (factoryWasFound) symbol = getSymbol("factory.symbol", "🏭");
				else if (game.isRememberedSpecial(position)) {
					if (!cell.isPassable()) {
						symbol = getSymbol("wall.symbol", "🧱");
						if (currentMode == DisplayMode::HighlightObstacles) color = getCellColor("wall.highlight.color", "\033[1;41m");
					} else if (cell.getMovementCost() >= 3) symbol = getSymbol("swamp.symbol", "🟫");
					else if (cell.getMovementCost() == 2) symbol = getSymbol("forest.symbol", "🌲");
				}
				if (currentMode == DisplayMode::HighlightStatuses &&
					game.isRememberedStatusCell(position) && !factoryWasFound) {
					color = getCellColor("status.highlight.color", "\033[1;44m");
				}
			}
			printCell(symbol, color);
		}
		std::cout << '\n';
	}
	std::cout << "\nЛегенда: 🤖 — игрок, 👽 — союзник, 👾 — враг, 🏭 — завод, "
		<< "🧱 — стена, 🌲 — лес (стоимость 2), 🟫 — болото (стоимость 3), "
		<< "🟩 — земля, ⬛ — неизвестная клетка\n";

	std::cout << "\nСпособности: ";
	if (player.getAbilities().empty()) std::cout << "нет";
	for (std::size_t i = 0; i < player.getAbilities().size(); ++i) {
		if (i > 0) std::cout << ", ";
		std::cout << player.getAbilities()[i]->getName()
			<< " (" << player.getAbilities()[i]->getEnergyCost() << " энергии)";
	}
	std::cout << "\nСтатусы: ";
	bool hasDisplayedStatus = false;
	for (const auto& status : player.getStatuses()) {
		if (status->isExpired()) continue;
		if (hasDisplayedStatus) std::cout << ", ";
		hasDisplayedStatus = true;
		std::cout << status->getDescription();
	}
	if (!hasDisplayedStatus) std::cout << "нет";
	std::cout << "\nИнвентарь: ";
	const Inventory* inventory = player.getInventory();
	if (inventory == nullptr || inventory->isEmpty()) {
		std::cout << "пуст";
	} else {
		std::cout << "аптечки " << inventory->getCount(ItemType::HealthKit)
			<< ", батареи " << inventory->getCount(ItemType::EnergyCell)
			<< ", усилители атаки " << inventory->getCount(ItemType::AttackBoost);
	}
	std::cout << '\n';

	if (!game.getLastMessage().empty()) {
		std::cout << "Событие: " << game.getLastMessage() << '\n';
	}

	if (currentMode == DisplayMode::HighlightStatuses) {
		std::cout << "\nКлетки с оставшимися статусами (координаты x y):\n";
		bool hasStatusCells = false;
		for (int y = 0; y < mapHeight; ++y) {
			for (int x = 0; x < mapWidth; ++x) {
				Position position{x, y};
				if (game.getFactory().contains(position)) continue;
				if (!game.isVisible(position) && !game.isRememberedStatusCell(position)) continue;
				std::vector<std::string> statusNames = game.getRememberedStatusNames(position);
				if (statusNames.empty()) continue;
				if (hasStatusCells) std::cout << '\n';
				hasStatusCells = true;
				std::cout << "(" << x << " " << y << "): ";
				for (std::size_t i = 0; i < statusNames.size(); ++i) {
					if (i > 0) std::cout << ", ";
					std::cout << statusNames[i];
				}
			}
		}
		if (!hasStatusCells) std::cout << "В известных клетках оставшихся статусов нет.";
		std::cout << '\n';
	}

	if (game.getState() == Game::State::Won) std::cout << "\n🏆 ПОБЕДА! Все вражеские роботы уничтожены! 🏆\n";
	else if (game.getState() == Game::State::Lost) std::cout << "\n💥 ПОРАЖЕНИЕ. Ваш робот уничтожен. 💥\n";
	else if (game.getState() == Game::State::Quit) std::cout << "\nИгра досрочно завершена.\n";
	else if (game.getState() == Game::State::Menu) std::cout << "\nВозврат в главное меню.\n";
	std::cout << '\n';
}

void Renderer::showMessage(const std::string& message) const {
	std::cout << "\n" << message << "\n";
}

void Renderer::showHelp() const {
	std::cout << "\n--- Управление ---\n"
		<< "W/A/S/D — движение. E — закончить ход.\n"
		<< "F — применить способность (можно использовать несколько раз за ход).\n"
		<< "Модификаторы сложности могут ограничивать использование способностей.\n"
		<< "I — открыть инвентарь и использовать предмет. V — сменить режим карты.\n"
		<< "H — помощь, Q — выход.\n"
		<< "K — сохранить, L — загрузить, M — главное меню.\n"
		<< "V переключает режимы: обычный, враги, стены, клетки со статусами.\n"
		<< "Синий фон оставляет смайлы видимыми и отмечает клетки со статусами.\n"
		<< "Дальний удар и телепортация запрашивают координаты x y.\n"
		<< "Радиус способностей считается по горизонтали и вертикали (манхэттенское расстояние).\n"
		<< "После движения или ожидания союзники и враги выполняют свои действия.\n"
		<< "K сохраняет, L загружает, M возвращает в главное меню.\n";
}

void Renderer::switchMode() {
	if (currentMode == DisplayMode::Standard) currentMode = DisplayMode::HighlightEnemies;
	else if (currentMode == DisplayMode::HighlightEnemies) currentMode = DisplayMode::HighlightObstacles;
	else if (currentMode == DisplayMode::HighlightObstacles) currentMode = DisplayMode::HighlightStatuses;
	else currentMode = DisplayMode::Standard;
}

std::string Renderer::getSymbol(const std::string&, const std::string& defaultSymbol) const {
	return defaultSymbol;
}

std::string Renderer::getCellColor(const std::string&, const std::string& defaultColor) const {
	return defaultColor;
}

void Renderer::clearScreen() const {
	std::cout << "\033[3J\033[2J\033[H" << std::flush;
}

void Renderer::printCell(const std::string& symbol, const std::string& color) const {
	if (!color.empty()) std::cout << color << symbol << "\033[0m";
	else std::cout << symbol;
}

std::string Renderer::getModeName() const {
	if (currentMode == DisplayMode::HighlightEnemies) return "подсветка врагов";
	if (currentMode == DisplayMode::HighlightObstacles) return "подсветка стен";
	if (currentMode == DisplayMode::HighlightStatuses) return "подсветка клеток со статусами";
	return "стандартный";
}