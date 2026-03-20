#include "drawgraph.h"
#include "graphview.h"
#include "qpainter.h"
#include "QGraphicsLineItem"
#include "QGraphicsEllipseItem"
#include "QGraphicsRectItem"
#include "QGraphicsTextItem"
#include "station.h"
#include <QMap>
#include <QMessageBox>

DrawGraph::DrawGraph(QGraphicsView* graphView, QGraphicsView* routeView,QObject *parent)
    : QObject(parent), m_graphView(graphView), m_routeView(routeView),m_graph(nullptr),m_route(nullptr)
{
    if (m_graphView) {
        m_scene = new QGraphicsScene(m_graphView);
        m_graphView->setScene(m_scene);
        m_graphView->setRenderHint(QPainter::Antialiasing, true);
    }

    // 初始化线路站点映射
    lineStations.clear();

    m_scene->setSceneRect(0, 0, maxSize, maxSize/1.5); // 设置场景尺寸********************调整大小
    m_graphView->centerOn(centerX,centerY);//修改视图中心
}

// 执行绘图
void DrawGraph::update() {
    if (!m_graphView || !m_graph || !m_scene) return;

    m_scene->clear(); // 清空旧内容

    // 绘制图例
    drawLegend();
    // 绘制线路
    drawLines();
    // 绘制站点
    drawStations();
}

//显示导航路径
void DrawGraph::drawRoute(QString start_station, QString end_station) {
    int start = m_graph->findStation(start_station);
    int end = m_graph->findStation(end_station);

    // 获取最短路径（原始站点名称数组）
    QVector<Station*> route = m_route->getShotestRoute(start, end);

    // 计算总距离和票价
    double totalDistance = m_route->getDistance(start, end);
    double price = m_route->calculatePrice(start, end);
    QString priceText = "全程:" + QString::number(totalDistance,'f',1) + "km,票价:"
                        + QString::number(price) + "元。";

    QGraphicsScene* scene = new QGraphicsScene(m_routeView);
    m_routeView->setScene(scene);

    // 在最左上方添加提示语
    QGraphicsTextItem* hintText = scene->addText(priceText, QFont("Arial", 14, QFont::Bold));
    hintText->setPos(0, 0);
    hintText->setDefaultTextColor(Qt::blue);

    // 创建显示用的路由数组（保留原始站点名称不变）
    QVector<QString> displayRoute;
    for (int i = 0; i < route.size(); ++i) {
        if (i == 0) {
            displayRoute.append("[起始站] " + route[i]->getName());
        } else {
            // 计算前一站到当前站的距离
            int prevIndex = m_graph->findStation(route[i-1]->getName());
            int currIndex = m_graph->findStation(route[i]->getName());

            if (prevIndex == -1 || currIndex == -1) {
                displayRoute.append("[错误] 无法找到站点: " + route[i]->getName());
                continue;
            }

            QString dist = QString::number(m_route->getDistance(prevIndex, currIndex),'f',3);
            displayRoute.append(QString("[第%1站]-> %2 (%3km)")
                                    .arg(i+1)
                                    .arg(route[i]->getName())
                                    .arg(dist));
        }
    }

    // 绘制路径
    const int x = 10;
    int y = 50;
    const int ySpacing = 70;

    int currentLine = -1;
    int nextLine = -1;

    for (int i = 0; i < route.size(); ++i) {
        // 如果不是最后一个站点
        if (i < route.size() - 1) {
            // 获取当前站点和下一个站点的索引
            int currentIndex = m_graph->findStation(route[i]->getName());
            int nextIndex = m_graph->findStation(route[i + 1]->getName());

            if (currentIndex == -1 || nextIndex == -1) {
                continue;
            }

            // 获取当前站点和下一个站点的线路信息
            QVector<int> currentLines = m_graph->getStation()->at(currentIndex).getLine();
            QVector<int> nextLines = m_graph->getStation()->at(nextIndex).getLine();

            // 找出当前路段共同使用的线路
            QVector<int> commonLines;
            for (int line : currentLines) {
                if (nextLines.contains(line)) {
                    commonLines.push_back(line);
                }
            }

            // 确定当前路段使用的线路
            if (!commonLines.isEmpty()) {
                // 优先使用之前使用的线路（如果可用）
                if (commonLines.contains(currentLine)) {
                    nextLine = currentLine;
                } else {
                    // 否则使用第一条可用线路
                    nextLine = commonLines.first();
                }
            } else {
                nextLine = -1;
            }

            // 如果是第一个站到第二个站，显示乘坐线路提示
            if (i == 0 && nextLine != -1) {
                QString firstLineText = " (乘坐" + lineNames.value(nextLine, "未知线路") + ")";
                displayRoute[0] = displayRoute[0] + firstLineText;
            }
        }

        // 绘制站点名称
        QFont font("Arial", 12, QFont::Bold);
        QGraphicsTextItem* text = scene->addText(displayRoute[i]);
        text->setFont(font);
        text->setPos(x, y);

        // 检查是否需要换乘
        if (currentLine != -1 && nextLine != currentLine) {
            QString transferText = "[换乘" + lineNames.value(nextLine, "未知线路") + "]";
            QGraphicsTextItem* transferHint = scene->addText(transferText);
            transferHint->setFont(QFont("Arial", 12, QFont::Bold));
            transferHint->setPos(x, y+30);
            transferHint->setDefaultTextColor(Qt::red);
        }

        currentLine = nextLine;
        y += ySpacing;
    }

    lightRoute(route);
}

void DrawGraph::dividLines(){
    if(!m_graph){return;}

    //按线路分开站
    QVector<Station>* stations = m_graph->getStation();
    for (Station& station : *stations) {
        for (int lineId : station.getLine()) {
            lineStations[lineId].push_back(&station);
        }
    }
    //对线路中的站点排序
    sortStations();
}

// code升序排序
bool compareCode(Station* sta1, Station* sta2, int lineId) {
    QVector<int> lines1 = sta1->getLine();
    QVector<int> codes1 = sta1->getCodes();
    QVector<int> lines2 = sta2->getLine();
    QVector<int> codes2 = sta2->getCodes();

    int index1 = -1;
    int index2 = -1;

    // 查找 lineId 在 sta1 的 m_line 中的索引
    for (int i = 0; i < lines1.size(); ++i) {
        if (lines1[i] == lineId) {
            index1 = i;
            break;
        }
    }

    // 查找 lineId 在 sta2 的 m_line 中的索引
    for (int i = 0; i < lines2.size(); ++i) {
        if (lines2[i] == lineId) {
            index2 = i;
            break;
        }
    }

    if (index1 != -1 && index2 != -1) {
        return codes1[index1] < codes2[index2];
    }

    return false;
}

void DrawGraph::sortStations() {
    for (auto it = lineStations.begin(); it != lineStations.end(); ++it) {
        int lineId = it.key();
        QVector<Station*>& stations = it.value();

        // 按lineId对应的m_code值,对站点列表进行排序
        std::sort(stations.begin(), stations.end(), [lineId](Station* sta1, Station* sta2) {
            return compareCode(sta1, sta2, lineId);
        });

        // 连接环线(将第一个元素压入末尾)
        if (lineId == 8 && !stations.isEmpty()) {
            stations.push_back(stations.front());
        }
    }
}

// 绘制站点
void DrawGraph::drawStations() {
    QBrush stationBrush(Qt::white);
    QPen stationPen(Qt::black);
    const int stationRadius = 6;

    QVector<Station>* stations = m_graph->getStation();
    for (Station& station : *stations) {
        //转化为场景坐标
        QPointF stationPos=station.getPosition();
        QPointF pos = transPoition(stationPos);

        QGraphicsEllipseItem* stationItem = m_scene->addEllipse(
            pos.x() - stationRadius, pos.y() - stationRadius,
            2 * stationRadius, 2 * stationRadius,
            stationPen, stationBrush
            );

        //可换乘点标黄
        if(station.getLine().size()>1){
            stationItem->setBrush(QBrush(Qt::yellow));
        }

        QGraphicsTextItem* stationNameItem = m_scene->addText(station.getName());
        stationNameItem->setFont(QFont("Arial", 7)); // 设置字体大小
        stationNameItem->setPos(pos.x() - stationRadius*4 , pos.y() - stationRadius*5);

        //绘制站点信息框
        drawStationTip(station,stationItem);
    }
}

//绘制站点信息框
void DrawGraph::drawStationTip(Station station,QGraphicsEllipseItem* stationItem){
    QPointF stationPos=station.getPosition();

    QString tip="站名：  "+station.getName()+"\n"+
                  "经度：  "+QString::number(stationPos.x(),'f',7)+"\n"+
                  "纬度：  "+QString::number(stationPos.y(),'f',7)+"\n"+
                  "线路："+station.getLineName();

    stationItem->setCursor(Qt::PointingHandCursor);
    stationItem->setToolTip(tip);
}

// 绘制线路
void DrawGraph::drawLines() {
    for (auto it = lineStations.begin(); it != lineStations.end(); ++it) {
        int lineId = it.key();
        QVector<Station*>& stations = it.value();

        QColor lineColor = lineColors.value(lineId, Qt::black);
        QPen linePen(lineColor);
        linePen.setWidth(2);

        for (int i = 0; i < stations.size() - 1; ++i) {
            Station* currentStation = stations[i];
            Station* nextStation = stations[i + 1];

            QPointF currentPos = transPoition(currentStation->getPosition());
            QPointF nextPos = transPoition(nextStation->getPosition());

            m_scene->addLine(currentPos.x(), currentPos.y(), nextPos.x(), nextPos.y(), linePen);
        }
        // 调整线路重叠的情况
        // for (int i = 0; i < stations.size() - 1; ++i) {
        //     linePen.setWidth(2);

        //     Station* currentStation = stations[i];
        //     Station* nextStation = stations[i + 1];

        //     QPointF currentPos = transPoition(currentStation->getPosition());
        //     QPointF nextPos = transPoition(nextStation->getPosition());

        //     if(currentStation->getLine().size() > 1){
        //         currentPos.setX(currentPos.x()+(1.0*rand()/RAND_MAX-0.5)*4+3);
        //         currentPos.setY(currentPos.y()+(1.0*rand()/RAND_MAX-0.5)*4+3);
        //     }
        //     if(nextStation->getLine().size() > 1){
        //         nextPos.setX(nextPos.x()+(1.0*rand()/RAND_MAX-0.5)*4+3);
        //         nextPos.setY(nextPos.y()+(1.0*rand()/RAND_MAX-0.5)*4+3);
        //     }

    }
}

// 绘制图例
void DrawGraph::drawLegend() {
    QFont legendFont("微软雅黑", 8);
    //(1000,1400)
    int y = 1700;
    int x = 2800;

    // 标题
    QGraphicsTextItem* legendTitle = new QGraphicsTextItem("线路图例");
    legendTitle->setFont(QFont("微软雅黑", 10, QFont::Bold));
    legendTitle->setPos(x, y);
    m_scene->addItem(legendTitle);
    x += 10;
    y += 30;


    for (int lineId : lineColors.keys()) {
        // 颜色方块
        QGraphicsRectItem* rect = new QGraphicsRectItem(
            x, y+10, 12, 12
            );
        rect->setBrush(lineColors[lineId]);
        m_scene->addItem(rect);

        // 线路名称
        // QMap<int, QString> lineNameMap{}
        QString lineName = lineNames.value(lineId);
        QGraphicsTextItem* text = new QGraphicsTextItem(lineName);
        text->setFont(legendFont);
        text->setPos(x+20, y + 2);
        m_scene->addItem(text);
        y += 20;
    }
}

//高亮站点
void DrawGraph::lightStaion(Station* station){
    QImage* img=new QImage;
    img->load("D:\\Afengfeng\\Qt\\GraphBuilder\\data\\mark.png");

    if(img->isNull()){
        QMessageBox::warning(nullptr, "错误", "图片加载失败");
    }
    QGraphicsPixmapItem* markItem = new QGraphicsPixmapItem(QPixmap::fromImage(*img));
    QPointF pos = transPoition(station->getPosition());

    markItem->setScale(0.05);
    markItem->setPos(pos.x() - img->width()*0.05 / 2, pos.y() - img->height()*0.05);
    //markItem->setPos(pos.x(), pos.y());
    m_scene->addItem(markItem);
}

void DrawGraph::lightLine(Station* station1,Station* station2){
    QPointF pos1=transPoition(station1->getPosition());
    QPointF pos2=transPoition(station2->getPosition());

    QColor lineColor=Qt::red;
    QPen linePen(lineColor);
    linePen.setWidth(8);

    m_scene->addLine(pos1.x(), pos1.y(), pos2.x(), pos2.y(), linePen);
}

void DrawGraph::lightRoute(QVector<Station*>& route) {
    update();

    if (route.isEmpty()) {
        return;
    }

    // 高亮起点和终点
    lightStaion(route.first());
    lightStaion(route.last());

    //高亮线段
    for (int i = 0; i < route.size() - 1; ++i) {
        Station* currentStation = route[i];
        Station* nextStation = route[i + 1];

        lightLine(currentStation, nextStation);
    }
}

QPointF DrawGraph::transPoition(QPointF pos) {
    if (!m_graph) return pos;

    // 获取所有站点
    QVector<Station>* stations = m_graph->getStation();
    if (stations->isEmpty()) return pos;

    // 找出经纬度的最大值和最小值
    double minLon = stations->first().getPosition().x();
    double maxLon = stations->first().getPosition().x();
    double minLat = stations->first().getPosition().y();
    double maxLat = stations->first().getPosition().y();
    for (const auto& station : *stations) {
        double lon = station.getPosition().x();
        double lat = station.getPosition().y();
        minLon = std::min(minLon, lon);
        maxLon = std::max(maxLon, lon);
        minLat = std::min(minLat, lat);
        maxLat = std::max(maxLat, lat);
    }

    // 计算经纬度的范围
    double lonRange = maxLon - minLon;
    double latRange = maxLat - minLat;
    const int viewWidth = 3000;
    const int viewHeight = 2000;

    // 计算缩放比例
    double scaleX = viewWidth / lonRange;
    double scaleY = viewHeight / latRange;

    // 转换坐标
    double lon = pos.x();
    double lat = pos.y();
    double x = (lon - minLon) * scaleX+100;
    double y = (maxLat - lat) * scaleY+100; // 注意：y 轴需要反转

    return QPointF(x, y);
}

void DrawGraph::zoomIn() {
    m_zoomFactor *= 1.1;
    applyZoom();
}

void DrawGraph::zoomOut() {
    m_zoomFactor /= 1.1;

    // 当接近初始值时直接重置
    if (std::abs(m_zoomFactor - 1.0) < 1e-5) {
        m_zoomFactor = 1.0;
    }

    applyZoom();
}

void DrawGraph::applyZoom() {
    m_graphView->resetTransform();
    m_graphView->scale(m_zoomFactor, m_zoomFactor);
}

void DrawGraph::setGraph(GraphView* graph) {
    m_graph = graph;
    dividLines();
}

void DrawGraph::setRoute(RoutePlan* route) {
    m_route = route;
}
