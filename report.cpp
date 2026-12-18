#include <iostream>
#include <fstream>
#include <iomanip>
#include <chrono>
#include <cmath>
#include <vector>
#include <algorithm>
#include "huffmanCoding.h"

using namespace std;

const uint64_t HEADER_SIZE = 4 + 8 + (256 * 8); // "HUF1" + original byte count + 256 freq counts

uint64_t getFileSize(const string& path)
{
    ifstream file(path, ios::binary | ios::ate);
    if (!file) return 0;

    return static_cast<uint64_t>(file.tellg());
}


string formatChar(unsigned char ch)
{
    if (ch == '\n') return "\\n";
    if (ch == '\r') return "\\r";
    if (ch == '\t') return "\\t";
    if (ch == ' ')  return "' '";

    if (ch >= 32 && ch <= 126)
    {
        string temp = " ";
        temp += static_cast<char>(ch);
        return temp;
    }
    

    return "0x" + to_string(static_cast<int>(ch)); // for numbers outside the viewable range
}

double getEntropy(const unordered_map<unsigned char, uint64_t>& freqMap, uint64_t total)
{
    if (total == 0) 
        return 0.0;

    double entropy = 0.0;
    for (const auto& entry : freqMap)
    {
        double p = static_cast<double>(entry.second) / total;
        entropy -= p * log2(p);
    }
    return entropy;
}

void showHistogram(const unordered_map<unsigned char, uint64_t>& freqMap, uint64_t total)
{
    vector<pair<unsigned char, uint64_t>> items(freqMap.begin(), freqMap.end());

    for (size_t i = 0; i < items.size(); i++)
    {
        size_t maxIdx = i;
        for (size_t j = i + 1; j < items.size(); j++)
        {
            if (items[j].second > items[maxIdx].second)
            {
                maxIdx = j;
            }
        }
        swap(items[i], items[maxIdx]);
    }

    cout << endl << "Frequency Histogram (Top 15): " << endl;
    uint64_t maxCount = items.empty() ? 1 : items[0].second;
    int limit = min(static_cast<int>(items.size()), 15);

    for (int i = 0; i < limit; i++)
    {
        unsigned char ch = items[i].first;
        uint64_t count = items[i].second;
        double portion = (static_cast<double>(count) / total) * 100.0;

        int barLen = static_cast<int>((static_cast<double>(count) / maxCount) * 30);
        string bar(barLen, '#');

        cout << left << setw(6) << formatChar(ch) << " | " << right << setw(8) << count << " (" << fixed << setprecision(2) << setw(5) << portion << "%) " << bar << endl;
    }
}

void analyzeFile(const string& inputFile, const string& outputFile)
{
    string compressedFile = outputFile;
    string decompressedFile = outputFile + ".out";

    auto t1 = chrono::high_resolution_clock::now();
    compressFile(inputFile, compressedFile);
    auto t2 = chrono::high_resolution_clock::now();
    double encodeTime = chrono::duration<double, milli>(t2 - t1).count();

    auto t3 = chrono::high_resolution_clock::now();
    decompressFile(compressedFile, decompressedFile);
    auto t4 = chrono::high_resolution_clock::now();
    double decodeTime = chrono::duration<double, milli>(t4 - t3).count();

    uint64_t origSize = getFileSize(inputFile);
    uint64_t compSize = getFileSize(compressedFile);
    uint64_t payloadSize = (compSize > HEADER_SIZE) ? (compSize - HEADER_SIZE) : 0;

    if (origSize == 0)
    {
        cout << "Empty file, nothing to analyze.\n";
        return;
    }

    double compressedRatio = static_cast<double>(compSize) / origSize;
    double payloadRatio = static_cast<double>(payloadSize) / origSize;

    double originalBpc = 8;
    double compressedBpc = (compSize * 8.0) / origSize;
    double payloadBpc = (payloadSize * 8.0) / origSize;

    string pathCopy = inputFile;
    auto freqMap = countFrequenciesofCharacters(pathCopy);
    double entropy = getEntropy(freqMap, origSize);

    cout << fixed << setprecision(3);

    cout << endl << "Compression Report " << endl;
    cout << "----------------------" << endl << endl;
    cout << "Original Size   = " << origSize << " bytes" << endl;
    cout << "Compressed Size = " << compSize << " bytes" << endl;
    cout << "Header     = " << HEADER_SIZE << " bytes" << endl;
    cout << "Compressed Payload  = " << payloadSize << " bytes" << endl << endl;

    cout << "Compressed Ratio (with header)  : " << compressedRatio
        << " (" << (1.0 - compressedRatio) * 100.0 << "% saved)" << endl;
    cout << "Compressed Payload Ratio (no payload)  : " << payloadRatio
        << " (" << (1.0 - payloadRatio) * 100.0 << "% saved)" << endl;


    cout << "Encode Time: " << encodeTime << " ms" << endl;
    cout << "Decode Time: " << decodeTime << " ms" << endl << endl;

    cout << "Entropy (limit) : " << entropy << " bits/char" << endl;
    cout << "Original Bits per character : " << originalBpc << endl;
    cout << "Compressed Bits per character    : " << compressedBpc << " bits/char" << endl;
    cout << "Payload Bits per character  : " << payloadBpc << " bits/char" << endl;
    cout << "Diff vs Entropy : +" << (payloadBpc - entropy) << " bits/char" << endl;

    showHistogram(freqMap, origSize);
}

