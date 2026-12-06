#pragma once
#include<unordered_map>
#include "Node.h"
#include<cstdint>
#include<string>

using namespace std;

unordered_map<unsigned char, uint64_t> countFrequenciesofCharacters(string& filepath);

Node* buildTree(unordered_map<unsigned char, uint64_t>& freqMap);

unordered_map<unsigned char, string> generateCodes(Node* root);

void destroyTree(Node* root);

void compressFile(const string& inputFilepath, const string& outputFilepath);

void decompressFile(const string& inputFilepath, const string& outputFilepath);