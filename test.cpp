#include<iostream>
#include "huffmanCoding.h"
#include<string>

using namespace std;
int main(int argc, char* argv[])
{
    if (argc == 1)
    {
        unordered_map<unsigned char, uint64_t> freqs = {
            {'a', 3}, {'b', 2}, {'c', 1}
        };

        Node* root = buildTree(freqs);
        auto codes = generateCodes(root);
        for (auto& [ch, code] : codes)
        {
            cout << ch << " -> " << code << "\n";
        }
        destroyTree(root);
        return 0;
    }

    if (argc == 4)
    {
        try
        {
            string mode = argv[1];
            string input = argv[2];
            string output = argv[3];

            if (mode == "compress")
            {
                compressFile(input, output);
                cout << "Compressed " << input << " to " << output << "\n";
                return 0;
            }
            if (mode == "decompress")
            {
                decompressFile(input, output);
                cout << "Decompressed " << input << " to " << output << "\n";
                return 0;
            }
        }
        catch (const exception& error)
        {
            cerr << "Error: " << error.what() << "\n";
            return 1;
        }
    }

    cout << "Usage:\n";
    cout << "  test.exe compress <input-file> <compressed-file>\n";
    cout << "  test.exe decompress <compressed-file> <output-file>\n";
    return 1;
}