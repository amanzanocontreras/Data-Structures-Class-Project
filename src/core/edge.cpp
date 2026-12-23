#include "core/edge.h"

Edge::Edge(Vertex* destination, int weight, Edge* next)
	: weight(weight), next(next), destination(destination) {}

int Edge::getWeight() const { return weight; }
Edge* Edge::getNext() const { return next; }
Vertex* Edge::getDestination() const { return destination; }

void Edge::setWeight(int weight) { this->weight = weight; }
void Edge::setNext(Edge* next) { this->next = next; }
void Edge::setDestination(Vertex* destination) { this->destination = destination; }
