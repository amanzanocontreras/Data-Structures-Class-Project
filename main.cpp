#include <iostream>

#include "core/graph.h"
#include "core/cliController.h"

int main() {
	Graph parcelService;

	CLIController controller(parcelService);
	controller.start();

	return 0;
}
