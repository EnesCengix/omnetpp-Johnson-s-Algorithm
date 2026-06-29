#include "Node.h"
#include <limits>
#include <queue>
#include <algorithm>

Define_Module(Node);

void Node::initialize()
{
    graph = {
        {0, 5, 8, 9},
        {std::numeric_limits<int>::max(), 0, 3, 4},
        {std::numeric_limits<int>::max(), std::numeric_limits<int>::max(), 0, 1},
        {std::numeric_limits<int>::max(), std::numeric_limits<int>::max(), std::numeric_limits<int>::max(), 0}
    };
    johnsonsAlgorithm();

    cMessage *msg = new cMessage("start");
    scheduleAt(simTime() + 1, msg);
}

void Node::handleMessage(cMessage *msg)
{
    if (msg->isSelfMessage()) {
        EV << "Following matrix shows the shortest distances between every pair of vertices:\n";
        for (int i = 0; i < dist.size(); ++i) {
            for (int j = 0; j < dist[i].size(); ++j) {
                if (dist[i][j] == std::numeric_limits<int>::max()) {
                    EV << "INF ";
                } else {
                    EV << dist[i][j] << " ";
                }
            }
            EV << "\n";
        }
        delete msg;
    }
}

void Node::johnsonsAlgorithm()
{
    int V = graph.size();
    h.resize(V, 0);
    dist.resize(V, vector<int>(V, std::numeric_limits<int>::max()));

    bellmanFord(0);

    for (int u = 0; u < V; u++)
    {
        for (int v = 0; v < V; v++)
        {
            if (graph[u][v] != std::numeric_limits<int>::max())
                graph[u][v] += h[u] - h[v];
        }
    }

    for (int u = 0; u < V; u++)
        dijkstra(u);
}

void Node::bellmanFord(int src)
{
    int V = graph.size();
    vector<int> dist(V, std::numeric_limits<int>::max());
    dist[src] = 0;

    for (int i = 0; i < V - 1; i++)
    {
        for (int u = 0; u < V; u++)
        {
            for (int v = 0; v < V; v++)
            {
                if (graph[u][v] != std::numeric_limits<int>::max() && dist[u] != std::numeric_limits<int>::max() && dist[u] + graph[u][v] < dist[v])
                {
                    dist[v] = dist[u] + graph[u][v];
                }
            }
        }
    }

    for (int i = 0; i < V; i++)
        h[i] = dist[i];
}

void Node::dijkstra(int src)
{
    int V = graph.size();
    vector<int> dist(V, std::numeric_limits<int>::max());
    dist[src] = 0;
    vector<bool> visited(V, false);

    for (int i = 0; i < V - 1; i++)
    {
        int minDist = std::numeric_limits<int>::max(), minIndex;
        for (int v = 0; v < V; v++)
        {
            if (!visited[v] && dist[v] <= minDist)
            {
                minDist = dist[v];
                minIndex = v;
            }
        }

        int u = minIndex;
        visited[u] = true;

        for (int v = 0; v < V; v++)
        {
            if (!visited[v] && graph[u][v] != std::numeric_limits<int>::max() && dist[u] != std::numeric_limits<int>::max() && dist[u] + graph[u][v] < dist[v])
            {
                dist[v] = dist[u] + graph[u][v];
            }
        }
    }

    for (int i = 0; i < V; i++)
        this->dist[src][i] = dist[i] + h[i] - h[src];
}
