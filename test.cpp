#include <iostream>
#include <string>
#include "huffmanImplementation.cpp"
#include "report.cpp"

using namespace std;

int main(int argc, char* argv[])
{
    if (argc == 4)
    {
        try
        {
            string mode = argv[1];
            string input = argv[2];
            string output = argv[3];

            if (mode == "compress")
            {
                analyzeFile(input, output);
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