#include <iostream>

#include "graph.h"
#include "cliController.h"

int main() {
	CLIController controller = CLIController( new Graph() );
	controller.start();
	return 0;
}
