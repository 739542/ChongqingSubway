#include "routeplan.h"
#include "station.h"

using namespace std;

RoutePlan::RoutePlan(GraphView *graw):m_graphview(graw) {
    int n=m_graphview->m_station.size();

    // 初始化distance矩阵
    for (int i = 0; i < maxsize; ++i) {
        for (int j = 0; j < maxsize; ++j) {
            if (i == j) {
                distance[i][j] = 0; // 自己到自己的距离为 0
            } else {
                distance[i][j] = INF; // 其他点初始化为无穷大
            }
        }
    }

    // 将 GraphView 中的m_distance矩阵复制到RoutePlan的distance 矩阵
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            distance[i][j] = m_graphview->m_distance[i][j];
        }
    }

    //初始化route矩阵
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i !=j && distance[i][j] != INF) {
                m_route[i][j] = i;
            }
            else{
                m_route[i][j] = -1;
            }
        }
    }

    floyd();
}

double RoutePlan::getDistance(int start, int end){
    return distance[start][end];
}

void RoutePlan::floyd(){
    int n=m_graphview->m_station.size();

    //k为中间点
    //i、j为二位distant矩阵的索引
    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (distance[i][k] != INF
                    && distance[k][j] != INF
                    && (distance[i][k]+distance[k][j])<distance[i][j]) {
                    //更新以k为中间点的新路径
                    distance[i][j] = distance[i][k] + distance[k][j];
                    m_route[i][j] = m_route[k][j];
                }
            }
        }
    }
}

QVector<Station *> RoutePlan::getShotestRoute(int start,int end){
    int curr = end;
    QVector<Station *> path;

    while (curr != start) {
        path.prepend(&m_graphview->m_station[curr]);
        curr = m_route[start][curr]; // 回溯到前一个站点
    }
    path.prepend(&m_graphview->m_station[start]); // 添加起点站

    return path;
}

// void RoutePlan::Dijkstra(){
//     //初始化数据
//     int visit[maxsize] = { 0 };
//     for (int i = 0; i < G.vexnum; i++) {
//         route[i] = begain;
//         distant[i] = G.arcs[begain][i];
//     }
//     //出发点
//     visit[begain] = 1;
//     distant[begain] = 0;

//     int min, pos;
//     for (int i = 0; i < G.vexnum; i++) {
//         //找没被访问的最小值
//         min = inf;
//         pos = -1;

//         for (int j = 0; j < G.vexnum; j++) {
//             if (visit[j] == 0 && distant[j] < min) {
//                 min = distant[j];
//                 pos = j;
//             }
//         }

//         if (pos == -1) break;
//         //开始访问
//         visit[pos] = 1;

//         //更新路径和路径长度
//         int temp = 0;
//         for (int j = 0; j < G.vexnum; j++) {
//             temp = (G.arcs[pos][j] == inf) ? inf : (min + G.arcs[pos][j]);
//             if (temp < distant[j]) {
//                 route[j] = pos;
//                 distant[j] = temp;
//             }
//         }
//     }
// }

double RoutePlan::calculatePrice(int start, int end){
    int price=0;
    double dis=distance[start][end];

    if(dis <= 6.0){
        price=2;
    }else if(dis <= 11){
        price=3;
    }else if(dis <= 17){
        price=4;
    }else if(dis <= 24){
        price=5;
    }else if(dis <= 32){
        price=6;
    }else{
        price=7;
    }

    return price;
}

