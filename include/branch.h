#ifndef BRANCH_H
#define BRANCH_H

#include <string>

class Branch {
	private:
		std::string name;
		std::string direction;
		std::string phoneNumber;
		std::string openingHour;
		std::string closingHour;
	public:
		Branch(const std::string& name        = "",
		       const std::string& direction   = "",
		       const std::string& phoneNumber = "",
		       const std::string& openingHour = "",
		       const std::string& closingHour = "");

		const std::string& getName() const;
		const std::string& getDirection() const;
		const std::string& getPhoneNumber() const;
		const std::string& getOpeningHour() const;
		const std::string& getClosingHour() const;

		void setName(std::string);
		void setDirection(std::string);
		void setPhoneNumber(std::string);
		void setOpeningHour(std::string);
		void setClosingHour(std::string);
};

#endif

