// Centroid bag selection shared by TWD::TreeDecomposition and sspp::TreeDecomposition.
#pragma once

#include <vector>
#include <algorithm>

namespace twd_centroid {
using std::vector;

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

}  // namespace twd_centroid
