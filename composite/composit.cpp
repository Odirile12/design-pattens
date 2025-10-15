#include <iostream>
#include <string>
#include <vector>
#include <numeric>   // for accumulate
#include <algorithm> // for transform

// --- Component Interface ---
class Box {
public:
    virtual ~Box() {}
    virtual double calculatePrice() const = 0;
};

// --- Leaf Abstract Class (Product) ---
class Product : public Box {
protected:
    std::string title;
    double price;

public:
    Product(const std::string &title, double price)
        : title(title), price(price) {}

    double getPrice() const { return price; }
    std::string getTitle() const { return title; }
};

// --- Leaf Class: Book ---
class Book : public Product {
public:
    Book(const std::string &title, double price)
        : Product(title, price) {}

    virtual double calculatePrice() const {
        return getPrice();
    }
};

// --- Leaf Class: VideoGame ---
class VideoGame : public Product {
public:
    VideoGame(const std::string &title, double price)
        : Product(title, price) {}

    virtual double calculatePrice() const {
        return getPrice();
    }
};

// --- Composite Class ---
class CompositeBox : public Box {
private:
    std::vector<Box*> children;

public:
    CompositeBox(const std::vector<Box*> &boxes) {
        children = boxes;
    }

    virtual double calculatePrice() const {
        double sum = 0.0;
        for (size_t i = 0; i < children.size(); ++i) {
            sum += children[i]->calculatePrice();
        }
        return sum;
    }

    void add(Box* box) {
        children.push_back(box);
    }
};

// --- Example Usage ---
int main() {
    Book* book1 = new Book("Design Patterns", 50.0);
    VideoGame* game1 = new VideoGame("Zelda", 60.0);

    std::vector<Box*> boxItems;
    boxItems.push_back(book1);
    boxItems.push_back(game1);

    CompositeBox* giftBox = new CompositeBox(boxItems);

    std::cout << "Total Price: " << giftBox->calculatePrice() << std::endl;

    // cleanup
    delete book1;
    delete game1;
    delete giftBox;

    return 0;
}

