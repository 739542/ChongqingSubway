#ifndef GRAPHVIEW_H
#define GRAPHVIEW_H
#include <QString>
#include <QVector>
#include <QPointF>

#define maxsize 400
#define INF 1e9
const double EARTH_RADIUS = 6371.0; // 地球半径

class Station;

class GraphView
{
public:
    GraphView();
    ~GraphView();

    //储存站点信息
    void addStation(Station newStation);
    //查询站点编号
    int findStation(QString name);
    //获取站点容器
    QVector<Station>* getStation();
    //获取站点距离
    double getDistance(QString& station_from,QString station_to);

private:
    //读取文件数据
    void init(std::string fileName);

    int nums;
    QVector<Station> m_station;
    double m_distance[maxsize][maxsize];
    friend class RoutePlan;
};

//计算两点距离
double calculateDistance(QPointF pos1,QPointF pos2);

#endif // GRAPHVIEW_H

