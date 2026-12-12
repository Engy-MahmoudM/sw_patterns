#pragma once
#include <memory>
using namespace std;

class FoodPost;
class Donor;
struct PostData;

// Creator (abstract, Factory Method). orderPost() is the fixed workflow every post goes
// through; createPost() is the factory method that each Concrete Creator must implement.
// The Creator only knows the abstract FoodPost, never a concrete food type.
class PostCreator {
public:
    virtual ~PostCreator() {}

    shared_ptr<FoodPost> orderPost(int id, const shared_ptr<Donor>& donor,
                                   const PostData& data, int now) const;

protected:
    virtual shared_ptr<FoodPost> createPost(int id, const shared_ptr<Donor>& donor,
                                            const PostData& data, int now) const = 0;
};

// Concrete Creator: creates CookedMeal posts.
class CookedMealCreator : public PostCreator {
protected:
    shared_ptr<FoodPost> createPost(int id, const shared_ptr<Donor>& donor,
                                    const PostData& data, int now) const override;
};

// Concrete Creator: creates BakeryItem posts.
class BakeryItemCreator : public PostCreator {
protected:
    shared_ptr<FoodPost> createPost(int id, const shared_ptr<Donor>& donor,
                                    const PostData& data, int now) const override;
};

// Concrete Creator: creates PackagedFood posts.
class PackagedFoodCreator : public PostCreator {
protected:
    shared_ptr<FoodPost> createPost(int id, const shared_ptr<Donor>& donor,
                                    const PostData& data, int now) const override;
};

// Concrete Creator: creates Produce posts.
class ProduceCreator : public PostCreator {
protected:
    shared_ptr<FoodPost> createPost(int id, const shared_ptr<Donor>& donor,
                                    const PostData& data, int now) const override;
};
