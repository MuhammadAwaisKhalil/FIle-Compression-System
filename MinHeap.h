#pragma once
#include<vector>
#include<cstdint>
#include<stdexcept>
#include "Node.h"
using namespace std;

class MinHeap {
	public:
	void insert(Node* node) {
		if (!node) throw invalid_argument("MinHeap::insert:null node");
		data.push_back({ node, nextseq++ });
		siftUp(data.size() - 1);
	}

	Node* extractMin() {
		if (data.empty()) throw out_of_range("MinHeap::extractMin:empty Heap");
		Node* temp = data[0].node;
		data[0].node = data[data.size() - 1].node;
		data[0].seq = data[data.size() - 1].seq;

		data.pop_back();
		if (!data.empty()) {
			heapify(0);
		}

		return temp;
	}

	Node* peekMin() {
		if (data.empty()) throw out_of_range("MinHeap::peekMin:empty Heap");

		return data[0].node;
	}

	void buildFrom(vector<Node* >& nodes) {
		data.clear();
		nextseq = 0;

		for (Node* n : nodes) {
			if (!n) throw invalid_argument("MinHeap::buildFrom:null node");
			data.push_back({ n, nextseq++ });
		}

		for (int i = static_cast<int>(data.size()) / 2 - 1; i >= 0; i--) {
			heapify(i);
		}
	}
	size_t getSize() const{
		return data.size();
	}

	bool isEmpty() const{
		return data.empty();
	}


private:
	struct Entry { Node* node; uint64_t seq; };
	vector<Entry> data;
	uint64_t nextseq = 0;


	bool isLess(Entry& a, Entry& b) {
		if (a.node->freq != b.node->freq) return a.node->freq < b.node->freq;
		return a.seq < b.seq;
	}

	void siftUp(int i) {
		int p;
		while (i > 0) {
			p = (i - 1) / 2;
			if (!isLess(data[i], data[p]))break;
			swap(data[i], data[p]);
			i = p;
		}
	}

	void heapify(int i) {
		int n = data.size();
		int l, r, smallest;
		while (true) {
			l = 2 * i + 1;
			r = l + 1;
			smallest = i;

			if (l < n && isLess(data[l], data[smallest])) smallest = l;
			if (r < n && isLess(data[r], data[smallest])) smallest = r;
			if (smallest == i) break;
			swap(data[i], data[smallest]);
			i = smallest;
		}
	}
};