#pragma once
#include <memory>
#include <vector>
#include "models/claim_request.hpp"
#include "patterns/command/command.hpp"
using namespace std;

class FoodPost;
class PickupStrategy;
class Receiver;

// Concrete Command: gives the post (the Receiver) a pickup strategy and resolves its claims.
// undo() puts the post back to Live.
class ResolveClaimsCommand : public Command {
public:
    ResolveClaimsCommand(const shared_ptr<FoodPost>& post, const shared_ptr<PickupStrategy>& strategy);
    void execute() override;
    void undo() override;
    int winnerId() const;

private:
    shared_ptr<FoodPost> post_;
    shared_ptr<PickupStrategy> strategy_;
};

// Concrete Command: the winner cancels; undo() gives the post back to that same winner.
// It remembers the winner and the requests, like a fan command remembers its previous speed.
class CancelClaimCommand : public Command {
public:
    explicit CancelClaimCommand(const shared_ptr<FoodPost>& post);
    void execute() override;
    void undo() override;

private:
    shared_ptr<FoodPost> post_;
    shared_ptr<Receiver> previousWinner_;
    vector<ClaimRequest> previousRequests_;
};
