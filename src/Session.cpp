#include "Session.h"

Session::Session(int mode, unsigned seed, std::string maps)
	: mode_(mode), seed_(seed), maps_(std::move(maps)), campaign_(createCampaign()) {}

Session::Campaigns Session::createCampaign() const {
	if (mode_ != 1 && !maps_.empty()) throw std::invalid_argument("Карты нужны только в фиксированном режиме");
	switch (mode_) {
	case 1: return Campaigns(std::in_place_type<Campaign<FixedLevels>>, maps_, seed_);
	case 2: return Campaigns(std::in_place_type<Campaign<RandomLevels<3>>>, maps_, seed_);
	case 3: return Campaigns(std::in_place_type<Campaign<RandomLevels<0>>>, maps_, seed_);
	default: throw std::invalid_argument("Режим должен быть от 1 до 3");
	}
}

const Game& Session::game() const {
	return std::visit([](const auto& campaign) -> const Game& { return campaign.game(); }, campaign_);
}

int Session::level() const {
	return std::visit([](const auto& campaign) { return campaign.level(); }, campaign_);
}

bool Session::choosing() const {
	return std::visit([](const auto& campaign) { return campaign.choosing(); }, campaign_);
}

std::string Session::act(const ConsoleCommand& command) {
	commands_.push_back(command.text());
	try {
		return std::visit([&](auto& campaign) { return campaign.act(command); }, campaign_);
	} catch (...) {
		commands_.pop_back();
		throw;
	}
}
