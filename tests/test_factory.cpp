#include <memory>
#include <string>
#include "test_helper.hpp"
#include "common/errors.hpp"
#include "models/food_post.hpp"
#include "models/users.hpp"
#include "patterns/decorator/pickup_service.hpp"
#include "patterns/facade/surplus_service.hpp"
#include "patterns/factory/post_creator.hpp"
using namespace std;

static PostData makeData(const string& type) {
    PostData data;
    data.postType = type;
    data.title = "test food";
    data.quantity = 10;
    data.minutesUntilExpiry = 120;
    return data;
}

// The test only knows the abstract Creator; each Concrete Creator decides what to create.
static void checkType(const PostCreator& creator, const shared_ptr<Donor>& donor,
                      const string& type, int expectedShelf, const string& expectedUnit) {
    shared_ptr<FoodPost> post = creator.orderPost(1, donor, makeData(type), 0);
    check(post->typeName() == type, type + ": typeName() matches");
    check(post->maxShelfMinutes() == expectedShelf, type + ": shelf life is " + to_string(expectedShelf));
    check(post->unit() == expectedUnit, type + ": default unit is " + expectedUnit);
}

int main() {
    shared_ptr<Donor> donor = make_shared<Donor>(1, "Mona", "Cairo Bakery", "Maadi", 2, 3, true);

    checkType(CookedMealCreator(), donor, "cooked", 360, "portions");
    checkType(BakeryItemCreator(), donor, "bakery", 1440, "pieces");
    checkType(PackagedFoodCreator(), donor, "packaged", 4320, "packs");
    checkType(ProduceCreator(), donor, "produce", 2880, "kg");

    ProduceCreator produceCreator;
    shared_ptr<FoodPost> produce = produceCreator.orderPost(2, donor, makeData("produce"), 0);
    check(!produce->needsAllergenList(), "produce does not need an allergen list");
    check(produce->describe() == "Produce 'test food' (10 kg)", "describe() comes from the product class");
    check(produce->pickupService() && produce->pickupService()->describe() == "Receiver collects from donor",
          "orderPost() gives every new post the basic pickup");
    check(produce->stateName() == "Draft", "orderPost() returns a Draft post");

    SurplusService service;
    int donorId = service.registerDonor("Mona", "Cairo Bakery", "Maadi", 2, 3, true);
    string message;
    try {
        service.postFood(donorId, makeData("soup"));
    } catch (const ValidationError& error) {
        message = error.what();
    }
    check(message == "Unknown post type: soup", "unknown type throws ValidationError with a clear message");
    return testResult();
}
