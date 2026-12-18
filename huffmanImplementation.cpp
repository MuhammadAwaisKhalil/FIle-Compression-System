#include<iostream>
#include<fstream>
#include "Node.h"
#include<cstdint>
#include<unordered_map>
#include "MinHeap.h"
#include<string>
#include<stdexcept>
#include<cstring>
#include<algorithm>

using namespace std;

unordered_map<unsigned char, uint64_t> countFrequenciesofCharacters(string& filepath);

Node* buildTree(unordered_map<unsigned char, uint64_t>& freqMap);

unordered_map<unsigned char, string> generateCodes(Node* root);

void destroyTree(Node* root);

void compressFile(const string& inputFilepath, const string& outputFilepath);

void decompressFile(const string& inputFilepath, const string& outputFilepath);

namespace {
    const char HUFFMAN_MAGIC[] = "HUF1";
    const size_t SYMBOL_COUNT = 256;

    void writeUint64(ofstream& file, uint64_t value)
    {
        unsigned char bytes[8];
        for (int i = 0; i < 8; ++i)
        {
            bytes[i] = static_cast<unsigned char>((value >> (i * 8)) & 0xFF);
        }
        file.write(reinterpret_cast<char*>(bytes), 8);
    }

    uint64_t readUint64(ifstream& file)
    {
        unsigned char bytes[8];
        file.read(reinterpret_cast<char*>(bytes), 8);
        if (file.gcount() != 8)
        {
            throw runtime_error("Invalid Huffman file: truncated header");
        }

        uint64_t value = 0;
        for (int i = 0; i < 8; ++i)
        {
            value |= static_cast<uint64_t>(bytes[i]) << (i * 8);
        }
        return value;
    }
}

unordered_map<unsigned char, uint64_t> countFrequenciesofCharacters(string& filepath)
{
    unordered_map<unsigned char, uint64_t> freqMap;

    ifstream file(filepath, ios::binary);

    if(!file)
    {
        throw runtime_error("Error! Could not open File "+filepath);
    }
    unsigned char byte;
    while(file.read(reinterpret_cast<char*>(&byte), 1))
    {
        freqMap[byte]++;
    }

    return freqMap;
}

void compressFile(const string& inputFilepath, const string& outputFilepath)
{
    string mutableInputFilepath = inputFilepath;
    unordered_map<unsigned char, uint64_t> freqMap =
        countFrequenciesofCharacters(mutableInputFilepath);

    ofstream output(outputFilepath, ios::binary | ios::trunc);
    if (!output)
    {
        throw runtime_error("Error! Could not open output file " + outputFilepath);
    }

    uint64_t originalSize = 0;
    for (const auto& entry : freqMap)
    {
        originalSize += entry.second;
    }

    output.write(HUFFMAN_MAGIC, 4);
    writeUint64(output, originalSize);

    uint64_t frequencies[SYMBOL_COUNT] = {};
    for (const auto& entry : freqMap)
    {
        frequencies[static_cast<unsigned char>(entry.first)] = entry.second;
    }
    for (uint64_t frequency : frequencies)
    {
        writeUint64(output, frequency);
    }

    if (freqMap.empty())
    {
        output.close();
        if (!output)
        {
            throw runtime_error("Error! Could not finish writing " + outputFilepath);
        }
        return;
    }

    Node* root = buildTree(freqMap);
    unordered_map<unsigned char, string> codes = generateCodes(root);

    ifstream input(inputFilepath, ios::binary);
    if (!input)
    {
        destroyTree(root);
        throw runtime_error("Error! Could not reopen input file " + inputFilepath);
    }

    unsigned char buffer = 0;
    int bitCount = 0;
    unsigned char byte;
    while (input.read(reinterpret_cast<char*>(&byte), 1))
    {
        const string& code = codes.at(byte);
        for (char bit : code)
        {
            buffer = static_cast<unsigned char>((buffer << 1) |
                       (bit == '1' ? 1 : 0));
            ++bitCount;

            if (bitCount == 8)
            {
                output.put(static_cast<char>(buffer));
                buffer = 0;
                bitCount = 0;
            }
        }
    }

    if (bitCount > 0)
    {
        buffer <<= (8 - bitCount);
        output.put(static_cast<char>(buffer));
    }

    output.close();
    destroyTree(root);

    if (!output)
    {
        throw runtime_error("Error! Could not finish writing " + outputFilepath);
    }
}

void decompressFile(const string& inputFilepath, const string& outputFilepath)
{
    ifstream input(inputFilepath, ios::binary);
    if (!input)
    {
        throw runtime_error("Error! Could not open compressed file " + inputFilepath);
    }

    char magic[4];
    input.read(magic, 4);
    if (input.gcount() != 4 || memcmp(magic, HUFFMAN_MAGIC, 4) != 0)
    {
        throw runtime_error("Invalid Huffman file");
    }

    uint64_t originalSize = readUint64(input);
    unordered_map<unsigned char, uint64_t> frequencies;
    uint64_t headerFrequencySum = 0;

    for (size_t i = 0; i < SYMBOL_COUNT; ++i)
    {
        uint64_t frequency = readUint64(input);
        if (frequency > 0)
        {
            frequencies[static_cast<unsigned char>(i)] = frequency;
            headerFrequencySum += frequency;
        }
    }

    if (headerFrequencySum != originalSize)
    {
        throw runtime_error("Invalid Huffman file: header size mismatch");
    }

    if (frequencies.empty())
    {
        ofstream emptyOutput(outputFilepath, ios::binary | ios::trunc);
        if (!emptyOutput)
        {
            throw runtime_error("Error! Could not open output file " + outputFilepath);
        }
        if (originalSize != 0)
        {
            throw runtime_error("Invalid Huffman file: empty table with nonzero size");
        }
        return;
    }

    Node* root = buildTree(frequencies);
    ofstream output(outputFilepath, ios::binary | ios::trunc);
    if (!output)
    {
        destroyTree(root);
        throw runtime_error("Error! Could not open output file " + outputFilepath);
    }

    uint64_t written = 0;
    Node* current = root;
    unsigned char byte;

    while (written < originalSize && input.read(reinterpret_cast<char*>(&byte), 1))
    {
        for (int bitIndex = 7; bitIndex >= 0 && written < originalSize; --bitIndex)
        {
            bool bit = ((byte >> bitIndex) & 1U) != 0;

            if (current == root && root->isLeaf())
            {
                output.put(static_cast<char>(root->ch));
                ++written;
                continue;
            }

            current = bit ? current->right : current->left;
            if (!current)
            {
                destroyTree(root);
                throw runtime_error("Invalid Huffman file: corrupted bit data");
            }

            if (current->isLeaf())
            {
                output.put(static_cast<char>(current->ch));
                ++written;
                current = root;
            }
        }
    }

    destroyTree(root);

    if (written != originalSize)
    {
        throw runtime_error("Invalid Huffman file: decoded size does not match header");
    }
    output.close();
    if (!output)
    {
        throw runtime_error("Error! Could not finish writing " + outputFilepath);
    }
}
//Greedily builds the Tree by first adding smallest and replacing them in the tree their sum, like this until only 1 element remains which would be the root of the tree.
//Information about removed nodes is in the root returned itself as it is actually the tree built and we implement huffman encoding on it
Node* buildTree(unordered_map<unsigned char, uint64_t>& freqMap)
{
    if(freqMap.empty())
    {
        throw invalid_argument("Cannot compress empty file!");
    }

    vector<Node*> nodes;

    for(auto charInfo:freqMap)
    {
        nodes.push_back(new Node(charInfo.first, charInfo.second));
    }
     // Make tie-breaking identical in compress and decompress:
    // unordered_map iteration order is not deterministic across insertion histories.
    sort(nodes.begin(), nodes.end(),
         [](Node* x, Node* y) { return x->ch < y->ch; });

    if(nodes.size()==1)
    {
        Node* node = nodes[0];

        return new Node('\0', node->freq, node, nullptr);
    }

    MinHeap heap;
    heap.buildFrom(nodes);

    while(!heap.isEmpty()&&heap.getSize()>1)
    {
        Node* a = heap.extractMin();
        Node* b = heap.extractMin();

        Node* mergedNode = new Node('\0', a->freq+b->freq, a, b);

        heap.insert(mergedNode);
    }

    return heap.extractMin();

}

void generatorHelper(Node* root, unordered_map<unsigned char, string>& codes, string path)
{
    if(!root)return;

    if(root->isLeaf())
    {
        codes[root->ch] = path.empty() ? "0":path;
    }

    generatorHelper(root->left, codes, path+"0");
    generatorHelper(root->right, codes, path+"1");
}

unordered_map<unsigned char, string> generateCodes(Node* root)
{
    unordered_map<unsigned char, string> codes;
    if(root)
    {
        generatorHelper(root, codes, "");
    }

    return codes;
}




void destroyTree(Node* root)
{
    if(!root)return;
    destroyTree(root->left);
    destroyTree(root->right);

    delete root;
}

void analyzeFile(const string& inputFile, const string& outputFile);