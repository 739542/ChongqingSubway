#include "mainwindow.h"
#include "drawgraph.h"
#include "station.h"
#include "ui_mainwindow.h"
#include <QMessageBox>
#include <QVBoxLayout>
#include <QMouseEvent>
#include <iostream>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_graph()
{
    ui->setupUi(this);

    start_station="";
    end_station="";

    // 初始化m_route
    m_route = new RoutePlan(&m_graph);

    // 初始化m_drawGraph
    m_drawGraph = new DrawGraph(ui->graphview,ui->routeView);
    m_drawGraph->setGraph(&m_graph);
    m_drawGraph->setRoute(m_route);
    m_drawGraph->update();

    // 启用鼠标追踪
    setMouseTracking(true);
}

MainWindow::~MainWindow()
{
    delete ui;
    delete m_route;
    delete m_drawGraph;
}

void MainWindow::on_startLineEdit_textChanged(const QString &arg1)
{
    start_station=ui->startLineEdit->text();
}


void MainWindow::on_endLineEdit_textChanged(const QString &arg1)
{
    end_station=ui->endLineEdit->text();
}


void MainWindow::on_navigateButton_clicked()
{
    // 检查输入的站点是否存在
    if (start_station == "" || end_station == "") {
        return;
    } else if (m_graph.findStation(start_station) == -1) {
        QMessageBox::warning(this, "错误", "起始站不存在");
        return;
    } else if (m_graph.findStation(end_station) == -1) {
        QMessageBox::warning(this, "错误", "终点站不存在");
        return;
    } else if (m_graph.findStation(start_station) == m_graph.findStation(end_station)) {
        QMessageBox::warning(this, "错误", "起始站和终点站不能相同");
        return;
    }

    m_drawGraph->drawRoute(start_station,end_station);
}

void MainWindow::on_clearButton_clicked()
{
    ui->endLineEdit->clear();
    ui->startLineEdit->clear();
    ui->searchLineEdit->clear();

    QGraphicsScene* newScene = new QGraphicsScene();
    ui->routeView->setScene(newScene);

    //清除高亮
    m_drawGraph->update();
}

void MainWindow::on_zoomInButton_clicked()
{
     m_drawGraph->zoomIn();
}


void MainWindow::on_zoomOutButton_clicked()
{
    m_drawGraph->zoomOut();
}

void MainWindow::on_searchButton_clicked()
{
    QString stationName=ui->searchLineEdit->text();
    int stationIndex=m_graph.findStation(stationName);
    if(stationIndex){
        Station sta=(*m_graph.getStation())[stationIndex];
        m_drawGraph->lightStaion(&sta);
    }
}

