#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

void startList() {
    std::cout << "Starting a new list..." << std::endl;

    std::vector<std::string> list;

    while (true) {
        std::string input;

        std::cout << "Enter item: ";

        std::getline(std::cin, input);

        if (input == "-1") {
            break;
        }
        if (input.empty()) continue;

        list.push_back(input);
    }

    std::cout << "List done. Here is your sorted list:" << std::endl;

    std::ranges::sort(list);

    if (list.empty()) {
        std::cout << "List is empty." << std::endl;
    }
    else {
        for (const std::string& item : list) {
            std::cout << item << std::endl;
        }
    }
}

int main() {
    std::cout << "Welcome to LexiSort!" << std::endl;
    std::cout << "This is a tool designed to sort your lists in alphabetical order." << std::endl;
    std::cout << "(type 'start' to start your list)" << std::endl;
    std::cout << "(type '-1' to finish your list)" << std::endl;
    std::cout << "(type 'quit' to exit)" << std::endl;

    while (true) {
        std::cout << "sort > ";

        std::string input;
        std::getline(std::cin, input);
        std::ranges::transform(input, input.begin(), [](const unsigned char c) {
            return std::tolower(c);
        });

        if (input == "start") {
            startList();
            continue;
        }

        if (input == "done") {
            std::cout << "No list in progress. Please start a new list first." << std::endl;
            continue;
        }

        if (input == "quit") {
            std::cout << "Exiting LexiSort. Goodbye!" << std::endl;
            break;
        }

        std::cout << "Invalid command. Please type 'start' to start a new list or 'quit' to exit." << std::endl;
    }

    return 0;
}
