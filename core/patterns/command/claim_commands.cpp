#include "patterns/command/claim_commands.hpp"
#include "models/food_post.hpp"
#include "models/users.hpp"
#include "patterns/strategy/pickup_strategy.hpp"
using namespace std;

ResolveClaimsCommand::ResolveClaimsCommand(const shared_ptr<FoodPost>& post,
                                           const shared_ptr<PickupStrategy>& strategy)
    : post_(post), strategy_(strategy) {}

void ResolveClaimsCommand::execute() {
    post_->setPickupStrategy(strategy_);
    post_->resolveClaims();
}

void ResolveClaimsCommand::undo() {
    post_->undoResolve();
}

int ResolveClaimsCommand::winnerId() const {
    return post_->claimedBy()->id();
}

CancelClaimCommand::CancelClaimCommand(const shared_ptr<FoodPost>& post) : post_(post) {}

void CancelClaimCommand::execute() {
    previousWinner_ = post_->claimedBy();
    previousRequests_ = post_->requests();
    post_->cancelClaim();
}

void CancelClaimCommand::undo() {
    post_->undoCancel(previousWinner_, previousRequests_);
}
