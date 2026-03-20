#ifndef DRAWGRAPH_H
#define DRAWGRAPH_H
#include "routeplan.h"
#include <QObject>
#include <QGraphicsView>
#include <QMap>
#define centerX 2000
#define centerY 1100
#define maxSize 3500
// static QMap<int, QString> lineNames = {
//         {1, "1号线"}, {2, "2号线"}, {3, "3号线"},
//         {4, "4号线"}, {5, "5号线"}, {6, "6号线"},
//         {7, "国博线"}, {8, "环线"}, {9, "9号线"},
//         {10,"10号线"},{11,"空港线"},{12,"江跳线"},
//         {13,"壁铜线"}
//     };

class GraphView;
class QGraphicsScene;

class DrawGraph : public QObject
{
    Q_OBJECT
public:
    DrawGraph(QGraphicsView* graphView, QGraphicsView* routeView,QObject *parent=nullptr);

    //绘制地铁图
    void update();
    //绘制导航路径
    void drawRoute(QString start_station,QString end_station);
    //放大视图
    void zoomIn();
    //缩小视图
    void zoomOut();
    //高亮线路
    void lightRoute(QVector<Station*>& route);
    //高亮站点
    void lightStaion(Station* station);
    //高亮线段
    void lightLine(Station* station1,Station* station2);
    //设置图
    void setGraph(GraphView* graph);
    //设置路径
    void setRoute(RoutePlan* route);

private:
    //按线路分离站点
    void dividLines();
    //调整站点顺序
    void sortStations();
    //绘制图例
    void drawLegend();
    //绘制线路
    void drawLines();
    //绘制站点
    void drawStations();
    //绘制站点信息框
    void drawStationTip(Station station, QGraphicsEllipseItem *stationItem);
    //缩放
    void applyZoom();
    //经纬度转化坐标
    QPointF transPoition(QPointF pos);

    //视图
    QGraphicsView* m_graphView;
    QGraphicsView* m_routeView;
    QGraphicsScene* m_scene;
    //缩放因子
    double m_zoomFactor = 1;
    //图数据
    GraphView* m_graph;
    QMap<int, QVector<Station*>> lineStations;
    RoutePlan* m_route;
    QMap<int, QColor> lineColors = {
        {1, Qt::red}, {2, Qt::green}, {3, Qt::blue},
        {4, Qt::yellow}, {5, Qt::darkBlue}, {6, Qt::magenta},
        {7, Qt::cyan}, {8, QColorConstants::Svg::purple}, {9, Qt::darkYellow}
    };

};

bool compareCode(Station* sta1,Station* sta2);
#endif // DRAWGRAPH_H
