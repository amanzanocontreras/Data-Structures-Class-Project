#include "core/graph.h"

#include <string>
#include <iostream>

#include "core/vertex.h"
#include "core/edge.h"
#include "core/branch.h"

Graph::Graph() : head(nullptr) {}

Graph::~Graph() {
	clear();
}

bool Graph::clear() {
	if ( isEmpty() ) return false;

	Vertex* it = head;

	while(it) {
		head = it->getNext();

		removeBidirectionalRoutes(it);

		delete it;

		it = head;
	}

	return true;
}

bool Graph::isEmpty() const {
	return ( head == nullptr );
}

Vertex* Graph::findVertex(const std::string& name) const {
	if ( isEmpty() ) return nullptr;

	Vertex* it = head;
	Branch* lb = nullptr;

	while ( it ) {
		lb = it->getBranch();

		if ( lb->getName() == name )
			break;
		it = it->getNext();
	}

	return it;
}

Branch* Graph::search(const std::string& name) const {
	Vertex* v = findVertex(name);
	if (v) return v->getBranch();

	return nullptr;
}

bool Graph::branchExists(const std::string& name) const {
	Branch* b = search(name);

	return ( b != nullptr );
}

bool Graph::routeExists(const std::string& origin, const std::string& destination) const {
	Vertex* originV = findVertex(origin);

	if ( !originV ) return false;

	Edge*   it = originV->getEdge();
	Branch* lb = nullptr;

	while (it) {
		lb = it->getDestination()->getBranch();

		if ( !lb || !(lb->getName() == destination) ) {
			it  = it->getNext();
			continue;
		}

		return true;
	}

	return false;
}

bool Graph::addBranch(Branch* b) {
	if ( isEmpty() ) {
		head = new Vertex();
		head->setBranch(b);

		return true;
	}

	Vertex* it = head;

	while (it) {
		if ( it->getNext() ) {
			it = it->getNext();
			continue;
		}

		Vertex* tmp = new Vertex();
		tmp->setBranch(b);
		it->setNext( tmp );
		return true;
	}

	return false;
}

bool Graph::addRoute(const std::string& originName, const std::string& destinationName, int weight) const {
	if ( isEmpty() ) return false;

	Vertex* origin      = findVertex(originName);
	Vertex* destination = findVertex(destinationName);

	if ( !origin || !destination ) return false;

	Edge* aux = new Edge(destination,
			     weight,
			     origin->getEdge());

	origin->setEdge( aux );

	aux = new Edge(origin,
		       weight,
		       destination->getEdge());

	destination->setEdge( aux );

	return true;
}

void Graph::removeBidirectionalRoutes(Vertex* v2remove) const {
	if ( !v2remove ) return;

	Edge* v2removeEdge = v2remove->getEdge();

	if ( !v2removeEdge ) return;

	while ( v2removeEdge ) {
		Vertex* dest = v2removeEdge->getDestination();

		v2removeEdge = v2removeEdge->getNext();

		removeRoute2Dest(v2remove, dest);
		removeRoute2Dest(dest, v2remove);
	}
}

bool Graph::removeBranch(const std::string& name) {
	if ( isEmpty() ) return false;

	Vertex* it  = head;
	Vertex* pre = nullptr;
	Branch* lb  = nullptr;

	while (it) {
		lb = it->getBranch();

		if ( !lb || !(lb->getName() == name) ) {
			pre = it;
			it  = it->getNext();
			continue;
		}

		if ( pre ) pre->setNext( it->getNext() );

		if ( it == head ) head = it->getNext();

		if ( it->getEdge() )
			removeBidirectionalRoutes(it);

		delete it;

		return true;
	}

	return false;
}

bool Graph::removeRoute2Dest(Vertex* origin, Vertex* destination) const {
	if ( !origin || !destination ) return false;

	Edge* auxEdge = origin->getEdge();
	Edge* preEdge = nullptr;

	while (auxEdge) {
		if ( auxEdge->getDestination() == destination ) {
			if ( auxEdge == origin->getEdge() ) 
				origin->setEdge( auxEdge->getNext() );

			if ( preEdge )
				preEdge->setNext( auxEdge->getNext() );

			delete auxEdge;
			return true;
		}
		preEdge = auxEdge;
                auxEdge = auxEdge->getNext();
	}

	return false;
}

bool Graph::removeRoute(const std::string& originName, const std::string& destinationName) const {
	if ( isEmpty() ) return false;

	Vertex* origin      = findVertex(originName);
	Vertex* destination = findVertex(destinationName);

	removeRoute2Dest(origin, destination);
	removeRoute2Dest(destination, origin);

	return true;
}

bool Graph::print() const {
	if ( isEmpty() ) return false;

	Vertex* it = head;

	while (it) {
		Branch* currentBranch = it->getBranch();
		Edge*   branchRoute   = it->getEdge();

		std::cout << "Branch    : "
			  << currentBranch->getName() << std::endl;

		std::cout << "Direction : "
			  << currentBranch->getDirection() << std::endl;

		std::cout << "Opens from " << currentBranch->getOpeningHour()
			  << " till "     << currentBranch->getClosingHour() << std::endl;

		std::cout << std::endl;

		if (branchRoute) {
			std::cout << " Routes" << std::endl;

			while (branchRoute) {
				std::cout << " - [ "
					  << branchRoute->getDestination()->getBranch()->getName()
					  << " ] : "
					  << branchRoute->getWeight()
					  << std::endl;
				branchRoute = branchRoute->getNext();
			}
			std::cout << std::endl;
		} else {
			std::cout << "This branch has no routes so far." << std::endl;
		}

		it = it->getNext();
	}

	return true;
}

bool Graph::prims() const {
	return true;
}

bool Graph::dijkstras() const {
	return true;
}

bool Graph::kruskals() const {
	return true;
}

