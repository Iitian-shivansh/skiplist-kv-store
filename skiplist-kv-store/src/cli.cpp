#include "skiplist.hpp"
#include "kv_store.hpp"
#include <iostream>
#include <string>
#include <sstream>
#include <fstream>
#include <vector>
#include <cstdlib>

void process_command(KVStore<int, std::string>& store, const std::string& line) {
    if (line.empty()) return;
    std::istringstream iss(line);
    std::string cmd;
    iss >> cmd;

    if (cmd == "insert") {
        int key;
        std::string value;
        if (iss >> key >> value) {
            store.insert(key, value);
            std::cout << "OK\n";
        } else {
            std::cout << "ERROR\n";
        }
    } else if (cmd == "get") {
        int key;
        if (iss >> key) {
            std::string value;
            if (store.search(key, value)) {
                std::cout << "FOUND " << value << "\n";
            } else {
                std::cout << "NOT_FOUND\n";
            }
        } else {
            std::cout << "ERROR\n";
        }
    } else if (cmd == "delete") {
        int key;
        if (iss >> key) {
            if (store.remove(key)) {
                std::cout << "OK\n";
            } else {
                std::cout << "NOT_FOUND\n";
            }
        } else {
            std::cout << "ERROR\n";
        }
    } else if (cmd == "range") {
        int lo, hi;
        if (iss >> lo >> hi) {
            auto res = store.range(lo, hi);
            std::cout << "RANGE_RESULT";
            for (const auto& kv : res) {
                std::cout << " " << kv.first << ":" << kv.second;
            }
            std::cout << "\n";
        } else {
            std::cout << "ERROR\n";
        }
    } else if (cmd == "size") {
        std::cout << "SIZE " << store.size() << "\n";
    } else if (cmd == "exit") {
        std::exit(0);
    } else {
        std::cout << "ERROR unknown command\n";
    }
}

int main(int argc, char* argv[]) {
    // Note: For now, hardcode K=int, V=std::string for simplicity.
    // We may templatize the CLI later.
    SkipList<int, std::string> sl;
    KVStore<int, std::string>& store = sl;

    if (argc > 1) {
        // Non-interactive mode (read from file)
        std::ifstream infile(argv[1]);
        if (!infile.is_open()) {
            std::cerr << "ERROR could not open file " << argv[1] << "\n";
            return 1;
        }
        std::string line;
        while (std::getline(infile, line)) {
            // Skip empty lines and comments if any
            if (line.empty() || line[0] == '#') continue;
            process_command(store, line);
        }
    } else {
        // Interactive mode (read from stdin)
        std::string line;
        while (std::getline(std::cin, line)) {
            process_command(store, line);
        }
    }

    return 0;
}
