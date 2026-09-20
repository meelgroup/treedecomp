// Centroid bag selection shared by TWD::TreeDecomposition and sspp::TreeDecomposition.
#pragma once

#include <vector>
#include <algorithm>
#include <cassert>

namespace twd_centroid {
using std::vector;

// Bags must be sorted. Rooted at bag 0, returns the number of vertices
// introduced in v's subtree and sets maxComp[v] to the largest component
// left once bag v's vertices are removed.
template<class NeighborsFn>
int imbalanceDfs(int v, int parent, const vector<vector<int>>& bags,
                 NeighborsFn&& neighbors, int nVerts, vector<int>& maxComp) {
  int own = 0;
  for (int x : bags[v]) {
    const bool inParent = parent != -1 &&
        std::binary_search(bags[parent].begin(), bags[parent].end(), x);
    if (!inParent) own++;
  }

  int intros = own;
  int largestChild = 0;
  for (int ch : neighbors(v)) {
    if (ch == parent) continue;
    const int childWeight =
        imbalanceDfs(ch, v, bags, neighbors, nVerts, maxComp);
    intros += childWeight;
    largestChild = std::max(largestChild, childWeight);
  }

  // The part above v also loses the vertices v shares with its parent,
  // they are in v's bag.
  const int shared = (int)bags[v].size() - own;
  maxComp[v] = std::max(largestChild, nVerts - intros - shared);
  return intros;
}

// The bag leaving the smallest largest component, the smaller bag on ties.
template<class NeighborsFn>
int mostCentralBag(const vector<vector<int>>& bags, NeighborsFn&& neighbors,
                   int nVerts, vector<int>* maxCompOut = nullptr) {
  const int n = (int)bags.size();
  vector<int> maxComp(n, -1);
  imbalanceDfs(0, -1, bags, neighbors, nVerts, maxComp);

  int best = 0;
  for (int v = 0; v < n; v++) {
    assert(maxComp[v] >= 0 && "bag tree is not connected");
    if (maxComp[v] < maxComp[best] ||
        (maxComp[v] == maxComp[best] && bags[v].size() < bags[best].size()))
      best = v;
  }

  if (maxCompOut) *maxCompOut = std::move(maxComp);
  return best;
}

template<class NeighborsFn>
int firstFoundDfs(int v, int parent, const vector<vector<int>>& bags,
                  NeighborsFn&& neighbors, int nVerts, int& centroid) {
  int intros = 0;
  for (int ch : neighbors(v)) {
    if (ch == parent) continue;
    intros += firstFoundDfs(ch, v, bags, neighbors, nVerts, centroid);
    if (centroid != -1) return intros;
  }
  for (int x : bags[v]) {
    const bool inParent = parent != -1 &&
        std::binary_search(bags[parent].begin(), bags[parent].end(), x);
    if (!inParent) intros++;
  }
  if (intros >= nVerts / 2) centroid = v;
  return intros;
}

// The first bag, in post-order from bag 0, whose subtree introduces
// >= nVerts/2 vertices. Bags must be sorted.
template<class NeighborsFn>
int firstFoundCentroid(const vector<vector<int>>& bags, NeighborsFn&& neighbors,
                       int nVerts) {
  int centroid = -1;
  firstFoundDfs(0, -1, bags, neighbors, nVerts, centroid);
  return centroid;
}

template<class NeighborsFn>
int centroidBag(const vector<vector<int>>& bags, NeighborsFn&& neighbors,
                int nVerts, bool useNew, vector<int>* maxCompOut = nullptr) {
  return useNew ? mostCentralBag(bags, neighbors, nVerts, maxCompOut)
                : firstFoundCentroid(bags, neighbors, nVerts);
}

}  // namespace twd_centroid
