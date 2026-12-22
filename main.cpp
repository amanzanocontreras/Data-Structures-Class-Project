#include <iostream>

#include "graph.h"
#include "cliController.h"

int main() {
	Graph parcelService;

	CLIController controller(parcelService);
	controller.start();

	return 0;
}
