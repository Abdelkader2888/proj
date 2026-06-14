#include "graphalgo.h"
#include <QSet>
#include <limits>

void GraphAlgo::addEdge(int u, int v, int weight)
{
    m_adj[u].append({v, weight});
    m_adj[v].append({u, weight});
}

void GraphAlgo::reset()
{
    m_adj.clear();
}

QPair<int, QVector<int>> GraphAlgo::shortestPath(int source, int target) const
{
    if (!m_adj.contains(source) || !m_adj.contains(target))
        return {-1, {}};
    if (source == target)
        return {0, {source}};

    QHash<int, int> dist;
    QHash<int, int> prev;
    QSet<int> visited;

    for (auto it = m_adj.constBegin(); it != m_adj.constEnd(); ++it)
        dist[it.key()] = std::numeric_limits<int>::max();

    dist[source] = 0;

    while (visited.size() < m_adj.size()) {
        int u = -1;
        int best = std::numeric_limits<int>::max();
        for (auto it = dist.constBegin(); it != dist.constEnd(); ++it) {
            if (!visited.contains(it.key()) && it.value() < best) {
                best = it.value();
                u = it.key();
            }
        }
        if (u == -1 || best == std::numeric_limits<int>::max()) break;
        if (u == target) break;
        visited.insert(u);

        for (const auto &edge : m_adj.value(u)) {
            int v = edge.first;
            int w = edge.second;
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                prev[v] = u;
            }
        }
    }

    if (!dist.contains(target) || dist[target] == std::numeric_limits<int>::max())
        return {-1, {}};

    QVector<int> path;
    for (int at = target; at != source; at = prev.value(at, -1)) {
        path.prepend(at);
        if (at == -1) return {-1, {}};
    }
    path.prepend(source);
    return {dist[target], path};
}
