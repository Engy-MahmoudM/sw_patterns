#pragma once
#include <memory>
#include "patterns/observer/observer.hpp"
using namespace std;

// Subject (interface): objects use it to register as observers and to remove themselves.
class Subject {
public:
    virtual ~Subject() {}
    virtual void registerObserver(const shared_ptr<Observer>& observer) = 0;
    virtual void removeObserver(const shared_ptr<Observer>& observer) = 0;
    virtual void notifyObservers() = 0;
};
