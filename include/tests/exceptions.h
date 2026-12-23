#ifndef CORE_EXCEPTIONS_H
#define CORE_EXCEPTIONS_H

#include <exception>

class NonExistentRouteError : public std::exception {
public:
    const char* what() const noexcept override {
        return "Route specified does not exist.";
    }
};

class NonExistentBranchError : public std::exception {
public:
    const char* what() const noexcept override {
        return "Branch specified does not exist.";
    }
};

class RouteDuplicationError : public std::exception {
public:
    const char* what() const noexcept override {
        return "Route has been duplicated.";
    }
};

class BranchDuplicationError : public std::exception {
public:
    const char* what() const noexcept override {
        return "Branch has been duplicated.";
    }
};

class SelfLoopError : public std::exception {
public:
    const char* what() const noexcept override {
        return "Origin and destination cannot be the same branch.";
    }
};

class InvalidRouteWeightError : public std::exception {
public:
    const char* what() const noexcept override {
        return "Route weight is invalid.";
    }
};

class NullBranchError : public std::exception {
public:
    const char* what() const noexcept override {
        return "Branch pointer cannot be null.";
    }
};

class EmptyGraphError : public std::exception {
public:
    const char* what() const noexcept override {
        return "Graph is empty.";
    }
};

class DanglingRoutesError : public std::exception {
public:
    const char* what() const noexcept override {
        return "Branch removal left dangling routes.";
    }
};

class RouteRemovalError : public std::exception {
public:
    const char* what() const noexcept override {
        return "Route could not be removed.";
    }
};

class BranchRemovalError : public std::exception {
public:
    const char* what() const noexcept override {
        return "Branch could not be removed.";
    }
};

#endif
