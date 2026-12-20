#ifndef EDGE_H
#define EDGE_H

class Vertex;

class Edge {
        private:
                int weight;
                Edge* next;
                Vertex* destination;

        public:
                Edge(Vertex* destination = nullptr,
		     int weight = 0,
		     Edge* next = nullptr);

                int getWeight() const;
                Edge* getNext() const;
                Vertex* getDestination() const;

                void setWeight(int weight);
                void setNext(Edge* next);
		void setDestination(Vertex* destination);
};

#endif
