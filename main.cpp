#include <iostream>

#include "graph.h"
#include "cliController.h"

int main() {
	std::cout << "Parcel Service Object being instantiated...";
	CLIController controller = CLIController( new Graph() );
	controller.start();
	std::cout << " Done" << std::endl;
	return 0;
}
