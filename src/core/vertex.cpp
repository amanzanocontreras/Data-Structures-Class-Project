#include "core/vertex.h"

Vertex::Vertex(Branch* branch, Vertex* next, Edge* headEdge)
	: branch(branch), next(next), headEdge(headEdge) {}

Vertex::~Vertex() {
	if (branch) delete branch;

	Edge* aux = headEdge;
	while(aux) {
		headEdge = aux->getNext();
		delete aux;
		aux = headEdge;
	}
}

Branch* Vertex::getBranch() const { return branch; }
Vertex* Vertex::getNext() const { return next; }
Edge* Vertex::getEdge() const { return headEdge; }

void Vertex::setBranch(Branch* branch) { this->branch = branch; }
void Vertex::setNext(Vertex* next) { this->next = next; }
void Vertex::setEdge(Edge* head) { this->headEdge = head; }
