#ifndef STATION_H
#define STATION_H
#include "qpoint.h"
#include <QString>
#include <QVector>
#include <QMap>

static QMap<int, QString> lineNames = {
    {1, "1号线"}, {2, "2号线"}, {3, "3号线"},
    {4, "4号线"}, {5, "5号线"}, {6, "6号线"},
    {7, "国博线"}, {8, "环线"}, {9, "9号线"},
    {10,"10号线"},{11,"空港线"},{12,"江跳线"},
    {13,"壁铜线"}
};

class Station
{
public:
    Station(QString name);
    Station(QString name, QVector<int> line,QVector<int>);

    //站点名称
    QString getName() const;
    //站点经纬度
    QPointF getPosition() const;
    //设置经纬度
    void setPosition(QPointF pos);
    //站点序号组
    QVector<int> getCodes() const;
    //站点序号
    int getCode(int n);
    //站点线路
    QVector<int> getLine() const;
    //线路名称
    QString getLineName() const;
    //设置线路
    void setLine(int line);
    //设置序号
    void setCode(int code);

private:
    QString m_name;
    //所在线路
    QVector<int> m_line;
    //每条线路中对应编号
    QVector<int> m_code;
    //站点经纬度
    QPointF m_pos;
};

#endif // STATION_H
