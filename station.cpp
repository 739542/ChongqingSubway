#include "station.h"
#include "graphview.h"

Station::Station(QString name)
    :m_name(name), m_pos(QPointF(0, 0))
{
    m_line = {};
    m_code={};
}

Station::Station(QString name, QVector<int> line,QVector<int> code)
    :m_name(name), m_line(line),m_code(code),m_pos(QPointF(0, 0))
{
}

QString Station::getName() const{
    return m_name;
}

QPointF Station::getPosition() const{
    return m_pos;
}

//对应线路组的序号组
QVector<int> Station::getCodes() const{
    return m_code;
}

int Station::getCode(int n){
    return m_code[n];
}

QVector<int> Station::getLine() const{
    return m_line;
}

QString Station::getLineName() const{
    QString name;
    for(int i=0;i<m_line.size();i++){
        name+=lineNames.value(m_line[i])+" ";
    }
    return name;
}

void Station::setLine(int line){
    m_line.push_back(line);
}

void Station::setCode(int code){
    m_code.push_back(code);
}

void Station::setPosition(QPointF pos){
    m_pos=pos;
}
