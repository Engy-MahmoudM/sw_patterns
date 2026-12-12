#include "patterns/observer/post_board.hpp"
using namespace std;

PostBoard::PostBoard() : event_(EventType::PostLive), post_(nullptr) {}

void PostBoard::registerObserver(const shared_ptr<Observer>& observer) {
    for (const shared_ptr<Observer>& existing : observers_) {
        if (existing == observer) {
            return;
        }
    }
    observers_.push_back(observer);
}

void PostBoard::removeObserver(const shared_ptr<Observer>& observer) {
    vector<shared_ptr<Observer>> kept;
    for (const shared_ptr<Observer>& existing : observers_) {
        if (existing != observer) {
            kept.push_back(existing);
        }
    }
    observers_ = kept;
}

void PostBoard::notifyObservers() {
    if (post_ == nullptr) {
        return;
    }
    for (const shared_ptr<Observer>& observer : observers_) {
        observer->update(event_, *post_);
    }
}

void PostBoard::setEvent(EventType event, const FoodPost& post) {
    event_ = event;
    post_ = &post;
    eventChanged();
}

void PostBoard::eventChanged() {
    notifyObservers();
}

int PostBoard::observerCount() const {
    return static_cast<int>(observers_.size());
}
