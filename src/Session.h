#pragma once

#include "Campaign.h"
#include "FixedLevels.h"
#include "RandomLevels.h"

#include <string>
#include <variant>
#include <vector>

class Session {
public:
	Session(int mode, unsigned seed, std::string maps);
	const Game& game() const;
	int level() const;
	bool choosing() const;
	std::string act(const ConsoleCommand& command);

private:
	friend class SaveFile;
	using Campaigns = std::variant<Campaign<FixedLevels>, Campaign<RandomLevels<3>>, Campaign<RandomLevels<0>>>;

	int mode_;
	unsigned seed_;
	std::string maps_;
	std::vector<std::string> commands_;
	Campaigns campaign_;

	Campaigns createCampaign() const;
};
