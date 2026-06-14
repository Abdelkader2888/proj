#ifndef GRAPHALGO_H
#define GRAPHALGO_H

#include <QHash>
#include <QVector>
#include <QString>

/// Взвешенный граф и поиск кратчайшего пути (Дейкстра).
class GraphAlgo
{
public:
    void addEdge(int u, int v, int weight);
    QPair<int, QVector<int>> shortestPath(int source, int target) const;
    void reset();

private:
    QHash<int, QVector<QPair<int,int>>> m_adj;
};

#endif // GRAPHALGO_H
