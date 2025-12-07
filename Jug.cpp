#include <iostream>
#include <vector>
#include <string>
#include <stack>
#include <iomanip>


#include "Jug.h"

using namespace std;

// Jug::~Jug(){

// }

unsigned state_number(unsigned a, unsigned b, unsigned Ca, unsigned Cb) {
  // Simple error handling.  In the program you'll never be out of
  // bounds
  if (a > Ca or b > Cb) {
    throw std::runtime_error("domain error");
  }

  return a*(Cb+1)+b;
}

Jug::Jug(int Ca, int Cb, int N, int cFA, int cFB, int ceA, int ceB, int cpAB, int cpBA){
    capacityA = Ca;
    capacityB = Cb;
    goal = N;
    costFillA = cFA;
    costFillB = cFB;
    costEmptyA = ceA;
    costEmptyB = ceB;
    costPourAB = cpAB;
    costPourBA = cpBA;
}

//solve is used to check input and find the solution if one exists
//returns -1 if invalid inputs. solution set to empty string.
//returns 0 if inputs are valid but a solution does not exist. solution set to empty string.
//returns 1 if solution is found and stores solution steps in solution string.
int Jug::solve(std::string &solution){
    // checks for invalid inputs
    if((capacityA <= 0 || capacityB <= 0 || capacityA >= capacityB || goal > capacityB || goal < 0 || capacityB > 1000)){
        solution = "";
        return -1;
    }

    if(costFillA < 0 || costFillB < 0 || costEmptyA < 0 || costEmptyB < 0 || costPourAB < 0 || costPourBA < 0){
        solution = "";
        return -1;
    }

    createGraph(states);

    // the dijstra step
    states[0].distance = 0;
    states[0].previous = infinity;
    
    while(true){
        // To do one step of Dijkstra, we look for the node with the shortest
        // distance that we have not yet visited
        unsigned distance = infinity;
        unsigned current = infinity;
        for(unsigned i=0; i<states.size(); ++i) {
            if (states[i].distance < distance and not states[i].visited) {
            distance = states[i].distance;
            current = i;
            }
        }
        if (distance == infinity) {
            break;
        }

        // To start with, the start node should be selected since it
        // has distance 0
        states[current].visited = true;

        // We need to look at each of the six actions... And see if it
        // takes us a shorter distance than we've seen before.  I demonstrate
        // with the "fillA" action, but you have to do all six paths out
        // of this node.  EVEN THE ONES THAT LEAD RIGHT BACK TO IT!!
        unsigned fillA = states[current].fillA;

        // The distance there is our current distance PLUS the cost
        // of doing a fillA
        unsigned fillA_distance = distance + costFillA;

        // We compare the distance we have saved there with the distance
        // that we get with this visit.  If it is shorter, we update
        // the distance AND the previous
        if (fillA_distance < states[fillA].distance) {
            states[fillA].distance = fillA_distance;
            states[fillA].previous = current;
        }
    }


    // start at the goal, keep iterating through the previous the state at the index at previous until we get to infinity (the start)
    // put all of this into a stack, and then to get the reverse just pop and top it all off, 
    // I also need to output the following operations to get there, just output the nodes

    //returns 0 if inputs are valid but a solution does not exist. solution set to empty string.
    if(state_number(goal, 0, capacityA, capacityB) == infinity){
        solution = "";
        return 0;
    }
    else{
        unsigned goalIndex = state_number(goal, 0, capacityA, capacityB);
        unsigned currIndex = goalIndex;
        
        // putting the path onto a stack
        stack<State *> stateStack;
        while(currIndex != infinity){
            stateStack.push(&states[currIndex]);
            currIndex = states[currIndex].previous;
        }

        // outputting the stpes in reverse order by taking the top and popping it off
        while(!stateStack.empty()){
            // store the top and then pop it off
            State* currState = stateStack.top();
            stateStack.pop();

            // now decide which output to cout
            if(currState->a == capacityA && currState->b == stateStack.top()->b){
                cout << "fill A" << endl;
            }
            else if(currState->b == capacityB && currState->a == stateStack.top()->a){
                cout << "fill B" << endl;
            }
            else if(currState->a == 0 && currState->b == stateStack.top()->b){
                cout << "empty A" << endl;
            }
            else if(currState->b == 0 && currState->a == stateStack.top()->a){
                cout << "empty B" << endl;
            }
            else if(currState->a > stateStack.top()->a && currState->b < stateStack.top()->b){
                cout << "pour A B" << endl;
            }
            else if(currState->b > stateStack.top()->b && currState->a < stateStack.top()->a){
                cout << "pour B A" << endl;
            }
        }
        return 1;
    }
}


void Jug::createGraph(vector<State> &states){
    for(unsigned int a=0; a < capacityA; ++a) {
        for(unsigned int b=0; b <= capacityB; ++b) {
        // Compute action fill A.  A will have Ca gallons. B unchanged
        // Compute action fill B.  A unchanged, B will have Cb gallons
        unsigned fillA = state_number(capacityA, b, capacityA, capacityB);
        unsigned fillB = state_number(a, capacityB, capacityA,capacityB);

        // For the empties... just set the appropriate amount to zero
        unsigned emptyA = state_number(0,b, capacityB,capacityB);
        unsigned emptyB = state_number(a,0, capacityA,capacityB);

        // For the transfers, we can only pour in as much as we have
        // in the "from" jug OR as much room as we have in the "to" jug
        unsigned transferFromA = std::min(a, capacityB-b);
        unsigned AtoB = state_number(a-transferFromA,b+transferFromA, capacityA, capacityB);
        unsigned transferFromB = std::min(b, capacityA-a);
        unsigned BtoA = state_number(a+transferFromB,b-transferFromB, capacityA, capacityB);
        
        // Note: We can use emplace_back here (look it up!)
        states.push_back(State(a,b, fillA,fillB, emptyA,emptyB, AtoB,BtoA));
        }
    }
}