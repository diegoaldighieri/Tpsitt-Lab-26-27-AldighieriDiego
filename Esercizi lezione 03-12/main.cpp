#include <iostream>


class Element {
    int* value;

public:
    Element() = default;
    Element(const int value): value(new int(value)) {}

    ~Element() {
        delete value;
    }

};

class Collection {
    Element *element1, *element2;
    public:
    Collection(const int el1, const int el2) {
        element1 = new Element(el1);
        element2 = new Element(el2);
    }

    ~Collection() {
        delete element1;
        delete element2;
        std::cout << "Collection distrutta" << std::endl;
    }
};

int main() {
    auto collection = new Collection(1,2);
    delete collection;
}