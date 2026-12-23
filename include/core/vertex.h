#ifndef VERTEX_H
#define VERTEX_H

#include "branch.h"
#include "edge.h"

class Edge;

class Vertex {
        private:
		Branch* branch;
		Vertex* next;
		Edge* headEdge; // Singly-linked list of Vertex's edges

        public:
		Vertex(Branch* branch = nullptr,
		       Vertex* next   = nullptr,
		       Edge* headEdge = nullptr);
		~Vertex();

		Branch* getBranch() const;
		Vertex* getNext() const;
		Edge* getEdge() const;

		void setBranch(Branch* branch);
		void setNext(Vertex* next);
		void setEdge(Edge* head);
};

#endif

