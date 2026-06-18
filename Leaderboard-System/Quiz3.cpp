#include <iostream>
#include <string>
using namespace std;

struct Item {
    string name;
    int stock;
};
//-----------------------------
void updateInventory(Item* ptr) {
    if (ptr->stock <= 10) {
        ptr->stock += 15;
        ptr->name = "Restocked_" + ptr->name;
    }
    else {
        ptr->stock -= 5;
    }
}

int main() {
    Item dataset[3] = {
        {"Tablet", 8},
        {"Laptop", 25},
        {"Phone",  12}
    };

    Item* p = &dataset[1];

    updateInventory(p);

    p--;

    updateInventory(p);

    for (int i = 0; i < 3; i++) {
        cout << dataset[i].name << ":" << dataset[i].stock << " ";
    }

    return 0;
}

