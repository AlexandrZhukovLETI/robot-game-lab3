#pragma once
#include "Session.h"
class SaveFile {
public:
	void write(const Session& session) const;
	Session read() const;
private:
	unsigned checksum(const std::string& data) const;
};
