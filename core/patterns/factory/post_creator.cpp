#include "patterns/factory/post_creator.hpp"
#include "models/food_post.hpp"
#include "models/post_data.hpp"
#include "patterns/decorator/pickup_service.hpp"
using namespace std;

// The fixed workflow: the subclass decides WHICH post to create, then every post
// gets the same starting pickup service.
shared_ptr<FoodPost> PostCreator::orderPost(int id, const shared_ptr<Donor>& donor,
                                            const PostData& data, int now) const {
    shared_ptr<FoodPost> post = createPost(id, donor, data, now);
    post->setPickupService(make_shared<BasicPickup>());
    return post;
}

shared_ptr<FoodPost> CookedMealCreator::createPost(int id, const shared_ptr<Donor>& donor,
                                                   const PostData& data, int now) const {
    return make_shared<CookedMeal>(id, donor, data, now);
}

shared_ptr<FoodPost> BakeryItemCreator::createPost(int id, const shared_ptr<Donor>& donor,
                                                   const PostData& data, int now) const {
    return make_shared<BakeryItem>(id, donor, data, now);
}

shared_ptr<FoodPost> PackagedFoodCreator::createPost(int id, const shared_ptr<Donor>& donor,
                                                     const PostData& data, int now) const {
    return make_shared<PackagedFood>(id, donor, data, now);
}

shared_ptr<FoodPost> ProduceCreator::createPost(int id, const shared_ptr<Donor>& donor,
                                                const PostData& data, int now) const {
    return make_shared<Produce>(id, donor, data, now);
}
