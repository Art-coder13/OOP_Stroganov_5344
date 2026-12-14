#include "InputSystem.h"
#include <iostream>
#include <limits>
#include "Inventory.h"
#include "Robot.h"

GameCommand InputSystem::readCommand() const {
	std::cout << "Команда (w/a/s/d, e — ждать, f — способность, i — предмет, v — режим, h — помощь, q — выход, k — сохранить, l — загрузить, m — меню): ";
	char userEnteredKey;
	if (!(std::cin >> userEnteredKey)) return GameCommand{GameCommand::Type::Quit};
	return GameCommand{inputConfig.commandForKey(userEnteredKey)};
}

bool InputSystem::loadConfig(const std::string& fileName) {
	return inputConfig.loadFromFile(fileName, configWarning);
}

const std::string& InputSystem::getConfigWarning() const { return configWarning; }

void InputSystem::addConfigWarning(const std::string& warning) {
	if (warning.empty() == false) {
		if (configWarning.empty() == false) {
			configWarning = configWarning + "\n";
		}
		configWarning = configWarning + warning;
	}
}

void InputSystem::waitForEnter(bool clearPendingInput) const {
	std::cout << "\nНажми Enter, чтобы продолжить...";
	if (clearPendingInput == true) {
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
	}
	std::string line;
	std::getline(std::cin, line);
}

AbilityType InputSystem::chooseStartingAbility() const {
	std::cout << "\nВыбери начальную способность:\n"
		<< "1 — Удар вокруг\n2 — Дальний удар\n3 — Лечение\n4 — Телепортация\n";
	int choice = 0;
	std::cout << "Номер: ";
	if (!(std::cin >> choice) || choice < 1 || choice > 4) {
		std::cin.clear();
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		std::cout << "Выбрано лечение по умолчанию.\n";
		return AbilityType::Healing;
	}
	return static_cast<AbilityType>(choice - 1);
}

AbilityType InputSystem::chooseAbility(const Robot& robot) const {
	const auto& abilities = robot.getAbilities();
	if (abilities.empty()) return AbilityType::AreaAttack;
	std::cout << "\nДоступные способности:\n";
	for (std::size_t i = 0; i < abilities.size(); ++i) {
		std::cout << i + 1 << " — " << abilities[i]->getName() << " (энергия: " << abilities[i]->getEnergyCost() << ")\n";
	}
	int choice = 0;
	std::cout << "Номер способности: ";
	if (!(std::cin >> choice) || choice < 1 || choice > static_cast<int>(abilities.size())) {
		std::cin.clear();
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		return abilities[0]->getType();
	}
	return abilities[static_cast<std::size_t>(choice - 1)]->getType();
}

bool InputSystem::readTargetPosition(Position& position) const {
	std::cout << "Введи координаты цели x y (координаты показаны на карте): ";
	if (!(std::cin >> position.x >> position.y)) {
		std::cin.clear();
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		return false;
	}
	return true;
}

bool InputSystem::chooseItem(const Robot& robot, ItemType& item) const {
	const Inventory* inventory = robot.getInventory();
	if (inventory == nullptr || inventory->isEmpty()) {
		std::cout << "Инвентарь пуст.\n";
		return false;
	}
	std::cout << "\nПредметы:\n";
	std::cout << "1 — Аптечка (" << inventory->getCount(ItemType::HealthKit) << ")\n";
	std::cout << "2 — Энергобатарея (" << inventory->getCount(ItemType::EnergyCell) << ")\n";
	std::cout << "3 — Усилитель атаки (" << inventory->getCount(ItemType::AttackBoost) << ")\n";
	int choice = 0;
	std::cout << "Номер предмета: ";
	if (!(std::cin >> choice) || choice < 1 || choice > 3) {
		std::cin.clear();
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		return false;
	}
	item = static_cast<ItemType>(choice - 1);
	if (inventory->getCount(item) == 0) {
		std::cout << "Такого предмета сейчас нет.\n";
		return false;
	}
	return true;
}

AbilityReward InputSystem::chooseRankReward(const Robot& robot) const {
	return chooseRankReward(robot, true);
}

AbilityReward InputSystem::chooseRankReward(const Robot& robot, bool allowUpgrade) const {
	std::vector<AbilityReward> rewards;
	const AbilityType allTypes[] = {AbilityType::AreaAttack, AbilityType::RangedAttack,
		AbilityType::Healing, AbilityType::Teleportation};
	const char* names[] = {"Удар вокруг", "Дальний удар", "Лечение", "Телепортация"};

	std::cout << "\nПовышение ранга! Выбери новую способность или улучшение:\n";
	for (int i = 0; i < 4; ++i) {
		AbilityReward reward;
		reward.abilityType = allTypes[i];
		reward.addNewAbility = !robot.hasAbility(allTypes[i]);
		reward.valid = reward.addNewAbility || allowUpgrade;
		if (reward.valid == true) {
			rewards.push_back(reward);
			std::cout << rewards.size() << " — " << (reward.addNewAbility ? "Получить: " : "Улучшить: ")
				<< names[i] << "\n";
		}
	}
	if (rewards.empty() == true) {
		AbilityReward emptyReward;
		return emptyReward;
	}
	int choice = 0;
	std::cout << "Номер: ";
	if (!(std::cin >> choice) || choice < 1 || choice > static_cast<int>(rewards.size())) {
		std::cin.clear();
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		return rewards[0];
	}
	return rewards[static_cast<std::size_t>(choice - 1)];
}

int InputSystem::chooseGameMode() const {
	std::cout << "\nВыбери режим игры:\n1 — Фиксированные уровни из файлов\n"
		<< "2 — Случайные уровни (5 уровней)\n3 — Бесконечный режим\n"
		<< "Выбор: ";
	int choice = 2;
	if (!(std::cin >> choice) || choice < 1 || choice > 3) {
		std::cin.clear();
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		return 2;
	}
	return choice;
}

int InputSystem::chooseMainMenuAction() const {
	std::cout << "\nГлавное меню\n"
		<< "1 — Новая игра\n2 — Загрузить игру\n0 — Выход\nВыбор: ";
	int choice = -1;
	if (!(std::cin >> choice)) {
		std::cin.clear();
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		return 0;
	}
	return choice;
}

int InputSystem::chooseDifficulty() const {
	std::cout << "\nСложность: 1 — Лёгкая, 2 — Обычная, 3 — Сложная\nВыбор: ";
	int choice = 2;
	if (!(std::cin >> choice) || choice < 1 || choice > 3) {
		std::cin.clear();
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		return 2;
	}
	return choice;
}

int InputSystem::chooseLogLevelMask() const {
	while (true) {
		std::cout << "\nУровни логирования (введи номера нужных категорий подряд):\n"
			<< "1 — события программы\n"
			<< "2 — события игры\n"
			<< "3 — ошибки программы\n"
			<< "4 — ошибки игры\n"
			<< "Примеры: 12 — события программы и игры, 134 — события программы и обе категории ошибок, 1234 — всё\n"
			<< "Введи цифры 1, 2, 3, 4 или 0 для отключения логирования: ";

		std::string enteredValue;
		if (!(std::cin >> enteredValue)) {
			return 15;
		}

		if (enteredValue == "0") {
			return 0;
		}

		int mask = 0;
		bool valid = enteredValue.empty() == false;

		for (std::size_t i = 0; i < enteredValue.size(); i++) {
			if (enteredValue[i] >= '1' && enteredValue[i] <= '4') {
				int categoryNumber = enteredValue[i] - '1';
				mask = mask | (1 << categoryNumber);
			} else {
				valid = false;
				break;
			}
		}

		if (valid == true && mask != 0) {
			return mask;
		}

		std::cout << "Некорректный ввод. Используй только цифры 1, 2, 3, 4 или отдельно 0.\n";
	}
}

std::string InputSystem::readSaveFileName() const {
	std::cout << "Имя файла сохранения (по умолчанию savegame.dat): ";
	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
	std::string fileName;
	std::getline(std::cin, fileName);
	if (fileName.empty() == true) {
		return "savegame.dat";
	}
	return fileName;
}