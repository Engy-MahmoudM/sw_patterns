#include "patterns/command/command_invoker.hpp"
#include "common/errors.hpp"
using namespace std;

void CommandInvoker::setCommand(const shared_ptr<Command>& command) {
    slot_ = command;
}

void CommandInvoker::buttonWasPressed() {
    if (!slot_) {
        throw InvalidActionError("No command set");
    }
    slot_->execute();
    done_.push_back(slot_);
}

void CommandInvoker::undoButtonWasPushed() {
    if (done_.empty()) {
        throw InvalidActionError("Nothing to undo");
    }
    shared_ptr<Command> last = done_.back();
    done_.pop_back();
    last->undo();
}

int CommandInvoker::size() const {
    return static_cast<int>(done_.size());
}
