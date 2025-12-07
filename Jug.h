#pragma once

#include <iostream>
#include <vector>
#include <climits>
#include <string>
#include <list>
#include <iomanip>
#include <limits>

using namespace std;

const unsigned infinity = numeric_limits<unsigned>::max();

struct State {
  int a; // Amount in jug A
  int b; // Amount in jug B

  // Where to go on each of the six actions
  unsigned fillA;
  unsigned fillB;
  unsigned emptyA;
  unsigned emptyB;
  unsigned AtoB;
  unsigned BtoA;

  // These fields are useful when we do Dijkstra's method
  unsigned previous;
  unsigned distance;
  bool visited;

  State(unsigned a=infinity,
	unsigned b=infinity,
	unsigned fillA=infinity,
	unsigned fillB=infinity,
	unsigned emptyA=infinity,
	unsigned emptyB=infinity,
	unsigned AtoB=infinity,
	unsigned BtoA=infinity)
    : a(a),
      b(b),
      fillA(fillA),
      fillB(fillB),
      emptyA(emptyA),
      emptyB(emptyB),
      AtoB(AtoB),
      BtoA(BtoA),
      previous(infinity),
      distance(infinity),
      visited(false)
  {
  }
};
 

class Jug {
    public:
        Jug(int,int,int,int,int,int,int,int,int);
        int solve(std::string &solution);
    private:

        std::vector<State> states;
        void createGraph(vector<State> &states);

        unsigned capacityA;
        unsigned capacityB;
        unsigned goal;
        unsigned costFillA;
        unsigned costFillB;
        unsigned costEmptyA;
        unsigned costEmptyB;
        unsigned costPourAB;
        unsigned costPourBA;
};
