#ifndef CLI_CONTROLLER_H
#define CLI_CONTROLLER_H

#include <string>

#include "vertex.h"
#include "edge.h"
#include "graph.h"

class CLIController {
	private:
		Graph& g;

		void mainMenu();
		void mainMenuDispatcher(int opt);

		bool addRoute();
		bool addBranch();
		bool displayBranches();

		bool removeRoute();
		bool removeBranch();
		bool clear();

		void prim();
		void dijkstra();
		void kruskal();

		void clearBuffer();
		std::string getInputLine(bool allowEmptyLine = false);
		int getIntNumber(int start=0, int end=100);
		float getFloatingNumber(float start=0, float end=100.0);

		std::string strToUpper(std::string str);

		constexpr std::string getHeaderSeparator(char charSeparator, int separatorSize);
		void printHeader(const std::string& msg);

	public:
		explicit CLIController(Graph& g);
		int start();
};

#endif

