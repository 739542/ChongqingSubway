
#include "graphview.h"
#include <iostream>
#include <fstream>
#include "graphview.h"
#include "station.h"
#include <fstream>
#include <sstream>
#include <cmath>
#include <QMessageBox>

GraphView::GraphView() {
    init("D:\\Afengfeng\\Qt\\GraphBuilder\\data\\line.txt");
}

GraphView::~GraphView(){}

void GraphView::addStation(Station newStation) {
    m_station.push_back(newStation);
    nums++;
}

int GraphView::findStation(QString name){
    for(int i=0;i<m_station.size();i++){
        if(m_station[i].getName() == name){
            return i;
        }
    }
    return -1;
}

QVector<Station>* GraphView::getStation(){
    return &m_station;
}

double GraphView::getDistance(QString& station_from,QString station_to){
    int start=findStation(station_from);
    int end=findStation(station_to);
    return m_distance[start][end];
}

double calculateDistance(QPointF pos1,QPointF pos2){
    double lon1 = pos1.x();
    double lat1 = pos1.y();
    double lon2 = pos2.x();
    double lat2 = pos2.y();

    // 将经纬度转换为弧度
    double lat1_rad = lat1 * M_PI / 180.0;
    double lon1_rad = lon1 * M_PI / 180.0;
    double lat2_rad = lat2 * M_PI / 180.0;
    double lon2_rad = lon2 * M_PI / 180.0;

    // 计算两个经纬度之间的弧度差
    double delta_lat = fabs(lat2_rad - lat1_rad);
    double delta_lon = fabs(lon2_rad - lon1_rad);

     // 根据球面三角法公式计算距离
    double a = sin(delta_lat / 2) * sin(delta_lat / 2) + cos(lat1_rad) * cos(lat2_rad) * sin(delta_lon / 2) * sin(delta_lon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    double distance = EARTH_RADIUS * c;

    return distance;
}

void GraphView::init(std::string fileName) {
    // 初始化距离矩阵
    for (int i = 0; i < maxsize; ++i) {
        for (int j = 0; j < maxsize; ++j) {
            if (i == j) {
                m_distance[i][j] = 0; // 自己到自己的距离为 0
            } else {
                m_distance[i][j] = INF; // 其他点初始化为无穷大
            }
        }
    }

    // 打开 line.txt 文件
    std::ifstream file(fileName);
    if (!file.is_open()) {
        QMessageBox::warning(nullptr,"错误", "没有站点信息文件");
        return;
    }

    int currentLineId = -1;
    std::string line;
    int lastStationId = -1;
    QPointF lastStationPos;
    while (std::getline(file, line)) {
        if (line.find("id:") == 0) {
            // 解析线路 ID
            currentLineId = std::stoi(line.substr(3));
            lastStationId = -1 ;
        }else if (line.find_first_of("0123456789") == 0) {
            // 解析站点信息
            std::istringstream iss(line);
            int stationIndex;
            std::string stationName;
            double longitude, latitude;
            char comma;

            iss >> stationIndex >> stationName >> longitude >> comma >> latitude;
            QString qStationName = QString::fromStdString(stationName);
            QPointF currentPos(longitude, latitude);

            // 检查站点是否已存在
            int stationId = findStation(qStationName);

            if (stationId == -1) {
                // 站点不存在，创建新的 Station 对象
                QVector<int> lines,codes;
                lines.push_back(currentLineId);
                codes.push_back(stationIndex);
                Station newStation(qStationName, lines, codes);
                newStation.setPosition(currentPos);
                addStation(newStation);
                stationId = m_station.size() - 1;
            } else {
                // 站点已存在，添加线路信息
                m_station[stationId].setLine(currentLineId);
                m_station[stationId].setCode(stationIndex);
            }

            // 计算相邻站点之间的距离
            if (lastStationId != -1) {
                double distance = calculateDistance(lastStationPos, currentPos);
                m_distance[stationId][lastStationId] = distance;
                m_distance[lastStationId][stationId] = distance;
            }

            lastStationId = stationId;
            lastStationPos = currentPos;
        }
    }

    //连接环线
    int index1=findStation("重庆西站");
    int index2=findStation("华龙");
    double distance = calculateDistance(m_station[index1].getPosition(), m_station[index2].getPosition());
    m_distance[index1][index2] = distance;
    m_distance[index2][index1] = distance;

    file.close();
}
