#pragma once
#include <memory>
#include <vector>
#include "patterns/command/command.hpp"
using namespace std;

// Invoker: like the remote control, it holds a command in its slot and runs it when the
// button is pressed. Every command that ran is kept, so undo can go back step by step.
class CommandInvoker {
public:
    void setCommand(const shared_ptr<Command>& command);
    void buttonWasPressed();
    void undoButtonWasPushed();
    int size() const;

private:
    shared_ptr<Command> slot_;
    vector<shared_ptr<Command>> done_;
};
