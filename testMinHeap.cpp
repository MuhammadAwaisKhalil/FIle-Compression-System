#include <cassert>
#include <iostream>
#include "MinHeap.h"

int main()
{
    MinHeap empty;
    assert(empty.isEmpty());
    assert(empty.getSize() == 0);

    try
    {
        empty.extractMin();
        assert(false);
    }
    catch (const std::out_of_range&)
    {
    }

    Node* low = new Node('a', 1);
    Node* equalOne = new Node('b', 3);
    Node* equalTwo = new Node('c', 3);

    MinHeap heap;
    heap.insert(equalOne);
    heap.insert(low);
    heap.insert(equalTwo);

    assert(heap.extractMin() == low);
    assert(heap.extractMin() == equalOne);
    assert(heap.extractMin() == equalTwo);
    assert(heap.isEmpty());

    MinHeap one;
    one.insert(low);
    assert(one.peekMin() == low);
    assert(one.extractMin() == low);
    assert(one.isEmpty());

    delete low;
    delete equalOne;
    delete equalTwo;

    std::cout << "MinHeap tests passed\n";
    return 0;
}
