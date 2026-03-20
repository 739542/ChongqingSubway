#ifndef ROUTEPLAN_H
#define ROUTEPLAN_H

#include "graphview.h"
#include <QString>
#include <QVector>

class RoutePlan
{
public:
    RoutePlan(GraphView* graw=nullptr);

    //启动函数
    void floyd();
    void Dijkstra();
    //获取距离
    double getDistance(int start,int end);
    //路程最短
    QVector<Station*> getShotestRoute(int start,int end);
    //最少换乘
    QVector<Station*> getLeastRoute(int start,int end);
    //计算票价
    double calculatePrice(int start,int end);

private:
    GraphView* m_graphview;
    double distance[maxsize][maxsize];
    int m_route[maxsize][maxsize];
};

#endif // ROUTEPLAN_H
