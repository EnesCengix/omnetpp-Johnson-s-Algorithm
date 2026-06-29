#ifndef __JOHNSONSALGORITHMSIM_NODE_H_
#define __JOHNSONSALGORITHMSIM_NODE_H_

#include <omnetpp.h>
#include <vector>

using namespace omnetpp;
using namespace std;

class Node : public cSimpleModule
{
  private:
    vector<vector<int>> graph;
    vector<int> h;
    vector<vector<int>> dist;

  protected:
    virtual void initialize() override;
    virtual void handleMessage(cMessage *msg) override;
    void johnsonsAlgorithm();
    void bellmanFord(int src);
    void dijkstra(int src);
};

#endif
