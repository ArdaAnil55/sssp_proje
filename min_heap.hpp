#ifndef MIN_HEAP_HPP
#define MIN_HEAP_HPP

#include <utility>
#include <vector>

struct HeapNode {
  long long dist;
  int u;
};

class MinHeap {
private:
  std::vector<HeapNode> data;

  void siftUp(int idx) {
    while (idx > 0) {
      int parent = (idx - 1) / 2;
      if (data[idx].dist < data[parent].dist) {
        std::swap(data[idx], data[parent]);
        idx = parent;
      } else {
        break;
      }
    }
    // idx > 0 olduğu sürece parent = (idx - 1) / 2 ile karşılaştırılır.
    // Eğer data[idx].dist < data[parent].dist ise swap yapar ve idx = parent
    // ile devam eder.
  }

  void siftDown(int idx) {
    int n = size();
    while (true) {
      int left = 2 * idx + 1;
      int right = 2 * idx + 2;
      int smallest = idx;

      if (left < n && data[left].dist < data[smallest].dist) {
        smallest = left;
      }
      if (right < n && data[right].dist < data[smallest].dist) {
        smallest = right;
      }
      if (smallest == idx) {
        break;
      }

      std::swap(data[idx], data[smallest]);
      idx = smallest;
    }

    // left = 2 * idx + 1, right = 2 * idx + 2.
    // idx, left ve right arasından en küçük dist değerine sahip olanı
    // (smallest) bulunur. Eğer smallest != idx ise swap yapılır ve idx =
    // smallest ile devam edilir.
  }

public:
  bool empty() const { return data.empty(); }
  int size() const { return static_cast<int>(data.size()); }

  void push(long long dist, int u) {
    data.push_back({dist, u});
    siftUp(size() - 1);
  }

  HeapNode pop() {
    HeapNode top = data[0];
    data[0] = data.back();
    data.pop_back();
    if (!data.empty()) {
      siftDown(0);
    }
    return top;
  }
};

#endif