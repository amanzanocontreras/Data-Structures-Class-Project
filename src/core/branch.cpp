#include <string>

#include "core/branch.h"

Branch::Branch(const std::string& name,
	       const std::string& direction,
	       const std::string& phoneNumber,
	       const std::string& openingHour,
	       const std::string& closingHour)
	: name(name),
	  direction(direction),
	  phoneNumber(phoneNumber),
	  openingHour(openingHour),
	  closingHour(closingHour) {}

const std::string& Branch::getName() const { return name; }
const std::string& Branch::getDirection() const { return direction; }
const std::string& Branch::getPhoneNumber() const { return phoneNumber; }
const std::string& Branch::getOpeningHour() const { return openingHour; }
const std::string& Branch::getClosingHour() const { return closingHour; }

void Branch::setName(std::string name) { this->name = name; }
void Branch::setDirection(std::string direction) { this->direction = direction; }
void Branch::setPhoneNumber(std::string phoneNumber) { this->phoneNumber = phoneNumber; }
void Branch::setOpeningHour(std::string openingHour) { this->openingHour = openingHour; }
void Branch::setClosingHour(std::string closingHour) { this->closingHour = closingHour; }
