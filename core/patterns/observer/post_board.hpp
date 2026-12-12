#pragma once
#include <memory>
#include <vector>
#include "patterns/observer/subject.hpp"
using namespace std;

// Concrete Subject: owns the latest event (its state) and the list of observers.
// setEvent() -> eventChanged() -> notifyObservers(), like setMeasurements() ->
// measurementsChanged() -> notifyObservers() in the weather station.
// It only knows the abstract Observer, never Receiver or Donor.
class PostBoard : public Subject {
public:
    PostBoard();

    void registerObserver(const shared_ptr<Observer>& observer) override;
    void removeObserver(const shared_ptr<Observer>& observer) override;
    void notifyObservers() override;

    void setEvent(EventType event, const FoodPost& post);
    void eventChanged();
    EventType currentEvent() const { return event_; }
    int observerCount() const;

private:
    EventType event_;
    const FoodPost* post_;
    vector<shared_ptr<Observer>> observers_;
};
