#ifndef GRAPH_H
#define GRAPH_H

#include <string>
#include "edge.h"
#include "vertex.h"
#include "branch.h"

class Graph {
	private:
		Vertex* head; // Singly-linked Vertex list
		Vertex* findVertex(const std::string& name) const;
		void removeBidirectionalRoutes(Vertex* v) const;
		bool removeRoute2Dest(Vertex* origin, Vertex* destination) const;

	public:
		Graph();
		~Graph();

		bool clear();

		Branch* search(const std::string& name) const;
		bool branchExists(const std::string& name) const;
		bool routeExists(const std::string& origin, const std::string& destination) const;
		bool isEmpty() const;

		bool addBranch(Branch* b);
		bool addRoute(const std::string& origin, const std::string& destination, int weight) const;

		bool removeBranch(const std::string& name);
		bool removeRoute(const std::string& origin, const std::string& destination) const;

		bool print() const;

		bool prims() const;
		bool dijkstras() const;
		bool kruskals() const;
};

#endif
