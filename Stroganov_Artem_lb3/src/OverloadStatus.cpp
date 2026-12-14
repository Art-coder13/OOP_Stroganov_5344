#include "OverloadStatus.h"

OverloadStatus::OverloadStatus() = default;
std::unique_ptr<RobotStatus> OverloadStatus::clone() const {
	return std::make_unique<OverloadStatus>(*this);
}

StatusType OverloadStatus::getType() const { return StatusType::Overload; }
std::string OverloadStatus::getName() const { return "Перегрузка"; }
std::string OverloadStatus::getDescription() const {
	return getName() + " (блокирует следующую попытку способности)";
}
void OverloadStatus::apply(Robot&) {}
void OverloadStatus::processTurn(Robot&) {}
bool OverloadStatus::isExpired() const { return false; }
bool OverloadStatus::blocksAbility() const { return true; }
int OverloadStatus::absorbDamage(int damage) { return damage; }
void OverloadStatus::combine(const RobotStatus&) {}