# Data Structures Class Project

> [Angel Manzano](https://amanzanocontreras.dev/github) - December 22,2026

Built in C++ 20 for my Data Structures class at CUCEI - UdeG.

I'm implementing a weighted undirected graph for a parcel delivery service using singly linked lists. Choosing singly linked lists instead of arrays or doubly linked lists makes searches, insertions, and deletions a bit more challenging—and a better way to show I can handle them with minimal resources. They do have their pros too, and later versions will move on to harder stuff.

This first version rebuilds the core logic from scratch as a starting point for more interesting features down the road: data loading and persistence (CSV and SQLite), multiple interfaces (a CLI controller and a REST API controller), and unit tests with a custom test engine covering the core logic—going well beyond the class assignment.

No STL—most of these features will be built from scratch.

with that said, There will be no STL usage and most of the listed features will be implemented from scratch.

## Diagrams

At a high level, the branch map for the parcel service looks like this: two branches connected by a route you can travel both ways. That's our undirected (bidirectional) weighted (each route has a cost) graph.

![High overview branch connections](docs/media/diagrams/high-overview-branch-connections.png)

Internally, it's structured like this:

- Each branch is referenced by a vertex, which points to the head of a singly linked list of edges holding all its routes.
- The graph keeps a singly linked list of all vertices.

![Graph implementation diagram](docs/media/diagrams/graph-implementation-diagram.png)

The class diagram (entity-relationship view) is as follows:

![Core Graph Class Diagraam](docs/media/diagrams/core-graph-class-diagram.png)

## Disclaimer

Feel free to use this project as a reference, just don't turn it in verbatim for assignments or school projects—or at least keep it on your own conscience if you do.

## AI Usage

When I use GenAI for this (and other projects), it's mostly to spot areas for improvement and check whether I'm aligned with standards—not to hand the whole problem over to a chatbot. To back that up, I'm attaching a list of [references](docs/references.md) (Stack Overflow, tutorials, cppreference, etc.) that you can use to dig into the docs yourself if you're learning.
