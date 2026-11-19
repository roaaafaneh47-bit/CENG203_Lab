#include <iostream>
#include "Labs/Labs.h"
using namespace std;
int main() {
    cout << "CENG203 - Data Structures Lab\n4. Week 4 - Stacks and queues\nEnter your choice: ";
    int choice;
    cout << " 4. Week 4" << endl;
    cout << " 6. Week 6 - Trees and BSTs" << endl;

    cin >> choice;

    switch (choice) {
    case 4: runWeek04(); break;
    case 6: runWeek06(); break;
    default: cout << "Invalid choice" << endl;
    }

    return 0;
}
