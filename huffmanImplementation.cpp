#include<iostream>
#include "huffmanCoding.h"
#include<fstream>
#include<cstdint>
#include "MinHeap.h"
#include<string>
#include<stdexcept>

using namespace std;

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