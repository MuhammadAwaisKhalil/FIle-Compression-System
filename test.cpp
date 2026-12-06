#include<iostream>
#include "huffmanCoding.h"

using namespace std;
int main()
{
    // Simulate "aaabbc" without needing a real file
    unordered_map<unsigned char, uint64_t> freqs = {
        {'a', 3}, {'b', 2}, {'c', 1}
    };

    Node* root = buildTree(freqs);
    auto codes = generateCodes(root);

    for (auto& [ch, code] : codes) {
        std::cout << ch << " -> " << code << "\n";
    }

   
    return 0;
}