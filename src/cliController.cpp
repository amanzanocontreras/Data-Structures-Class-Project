#include "cliController.h"

#include <iostream>
#include <string>
#include <stdexcept>
#include <limits>
#include <algorithm>

#include "graph.h"

CLIController::CLIController(Graph& ng): g(ng) {}

void CLIController::clearBuffer() {
	std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

std::string CLIController::getInputLine(bool allowEmptyLine) {
	std::string inp = "";
	while ( inp == "" && !allowEmptyLine )
		std::getline(std::cin, inp);

	return inp;
}

std::string CLIController::strToUpper(std::string str) {
	std::transform(str.begin(),
                   str.end(),
                   str.begin(),
                   [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
	return str;
}

int CLIController::getIntNumber(int start, int end) {
	int opt = -1;
	while (true) {
		std::cin >> opt;
		clearBuffer();

		if ( opt <= end && opt >= start)
			return opt;

		std::cout << "Wrong number provided. Range goes from " << start;
		std::cout << " to " << end << ". Please try again." << std::endl;
	}
}

float CLIController::getFloatingNumber(float start, float end) {
	float opt = -1;
	while (true) {
		std::cin >> opt;
		clearBuffer();

		if (opt <= end && opt>=start)
			return opt;

		std::cout << "Wrong number provided. Range goes from " << start;
                std::cout << " to " << end << ". Please try again." << std::endl;
	}
}

constexpr std::string CLIController::getHeaderSeparator(char charSeparator, int separatorSize) {
	std::string separator = "";
	for (int i=0; i<separatorSize; i++) separator+= charSeparator;
	return separator;
}

void CLIController::printHeader(const std::string& msg) {
	constexpr int headerWidth = 50;
	constexpr char separatorChar = '=';
	std::string separator = getHeaderSeparator(separatorChar, headerWidth);

	std::string headerTitle = "";
	for (int i=0; i<(headerWidth - msg.size())/2;i++)
		headerTitle += " "; // Add left padding spaces

	headerTitle += msg; // Add header title msg

	std::cout << std::endl;
	std::cout << separator << std::endl;
	std::cout << headerTitle << std::endl;
	std::cout << separator << std::endl;
	std::cout << std::endl;
}

int CLIController::start() {
	try {
		mainMenu(); 
	} catch (const std::runtime_error& e) {
		std::cerr << "Error: " << e.what() << std::endl;
		return 1;
	}

	return 0;
}

void CLIController::mainMenu() {
	int opt = 0; // Quit
	do {
		printHeader("Main Menu");

		std::cout << "1) Add Branch" << std::endl;
		std::cout << "2) Add Route" << std::endl;
		std::cout << "3) Remove Branch" << std::endl;
		std::cout << "4) Remove Route" << std::endl;
		std::cout << "5) List all" << std::endl;
		std::cout << "6) Calc MST (Kruskal's & Prim's)" << std::endl;
		std::cout << "7) Calc Shortest path from a Branch (Dijkstra's)" << std::endl;
		std::cout << "8) Clear" << std::endl;
		std::cout << "0) Quit" << std::endl;

		std::cout << ": ";
		opt = getIntNumber(0, 8);
		std::cout << std::endl;

		mainMenuDispatcher(opt);

	} while ( opt != 0 );
}

void CLIController::mainMenuDispatcher(int opt) {
	switch (opt) {
		case 0:
			clear();
			std::cout << "Quitting..." << std::endl;
			break;
		case 1:
			addBranch();
			break;
		case 2:
			addRoute();
			break;
		case 3:
			removeBranch();
			break;
		case 4:
			removeRoute();
			break;
		case 5:
			displayBranches();
			break;
		case 6:
			kruskal();
			prim();
			break;
		case 7:
			dijkstra();
			break;
		case 8:
			clear();
			break;
	}
}

bool CLIController::addRoute() {
	if ( g.isEmpty() ) {
                std::cout << "Cannot add route. No data found so far." << std::endl;
                return false;
        }

	printHeader("Adding Route");

	std::cout << "Origin Branch Name: ";
        std::string originName = strToUpper( getInputLine() );
        std::cout << std::endl;

	std::cout << "Destination Branch Name: ";
        std::string destinationName = strToUpper( getInputLine() );
        std::cout << std::endl;

	std::cout << "Route cost: ";
        int routeCost = getIntNumber();
        std::cout << std::endl;

	bool routeAdded = g.addRoute(originName,
				      destinationName,
				      routeCost);

	if ( routeAdded ) {
		std::cout << "Route from \"" << originName << "\" to \"" << destinationName << "\" added." ;
	} else {
		std::cout << "Could not add route. Please verify provided branch names.";
	}

	std::cout << std::endl;

	return routeAdded;
}

bool CLIController::addBranch() {
	printHeader("Adding Branch");

	std::cout << "Branch Name: ";
	std::string name = strToUpper( getInputLine() );

	std::cout << std::endl;

	if ( g.branchExists(name) ) {
		std::cout << "Could not add branch as it already exists.";
		return false;
	}

	std::cout << "Direction: ";
        std::string direction = getInputLine();
        std::cout << std::endl;

	std::cout << "Phone Number: ";
        std::string phoneNumber = getInputLine();
        std::cout << std::endl;

	std::cout << "Opening Hour: ";
        std::string openingHour = getInputLine();
        std::cout << std::endl;

	std::cout << "Closing Hour: ";
        std::string closingHour = getInputLine();
        std::cout << std::endl;

	Branch* b = new Branch(name, 
			       direction,
			       phoneNumber,
			       openingHour,
			       closingHour);

	bool branchAdded = g.addBranch(b);

	if ( branchAdded ) {
                std::cout << "Branch \"" << name << "\" successfully added." ;
        } else {
                std::cout << "Could not add Branch. Please try again later.";
        }

	return branchAdded;
}

bool CLIController::displayBranches() {
	if ( g.isEmpty() ) {
                std::cout << "Could not display branches. No data found so far." << std::endl;
                return false;
        }

	printHeader("Displaying branches");

	g.print();

	return true;
}

bool CLIController::removeRoute() {
	if ( g.isEmpty() ) {
		std::cout << "Cannot perform route removal. No data found so far." << std::endl;
		return false;
	}

	printHeader("Removing Route");

	std::cout << "Origin Branch Name: ";
        std::string originName = strToUpper( getInputLine() );

        std::cout << std::endl;

        std::cout << "Destination Branch Name: ";
        std::string destinationName = strToUpper( getInputLine() );
        std::cout << std::endl;

        bool routeRemoved = g.removeRoute(originName,
                                	   destinationName);

        if ( routeRemoved ) {
                std::cout << "Route from \"" << originName << "\" to \"" << destinationName << "\" removed." ;
        } else {
                std::cout << "Could not remove route. Please verify provided branch names.";
        }

        std::cout << std::endl;

        return routeRemoved;
}

bool CLIController::removeBranch() {
	if ( g.isEmpty() ) {
                std::cout << "Cannot perform branch removal. No data found so far." << std::endl;
                return false;
        }

	printHeader("Removing Branch");

	std::cout << "Branch Name: ";
	std::string name = strToUpper( getInputLine() );
	std::cout << std::endl;

	bool branchRemoved = g.removeBranch(name);

	if ( branchRemoved ) {
                std::cout << "Branch \"" << name << "\" and all their routes have been removed." << std::endl;
        } else {
                std::cout << "Could not remove branch. Please verify provided branch name." << std::endl;
        }

	return true;
}

bool CLIController::clear() {
	if ( g.isEmpty() ) {
                std::cout << "Cannot perform branch removal. No data found so far." << std::endl;
                return false;
        }

	printHeader("Clearing List");

	g.clear();

	return true;
}

void CLIController::prim() {
	printHeader("Prims");
}

void CLIController::dijkstra() {
	printHeader("Dijkstra");
}

void CLIController::kruskal() {
	printHeader("Kruskal");
}

