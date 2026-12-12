#pragma once
#include "common/event_type.hpp"
using namespace std;

class FoodPost;

// Observer (interface): anything that wants to hear about post events.
// update() is called for every event; each Concrete Observer decides what to do with it.
class Observer {
public:
    virtual ~Observer() {}
    virtual void update(EventType event, const FoodPost& post) = 0;
};
