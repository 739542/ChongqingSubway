#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "graphview.h"
#include "drawgraph.h"
#include "routeplan.h"
#include <QMainWindow>

class DrawGraph;

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    //绘图启动函数
    void drawGraph();

private slots:
    //起始站输入框
    void on_startLineEdit_textChanged(const QString &arg1);
    //终点站输入框
    void on_endLineEdit_textChanged(const QString &arg1);
    //导航按钮
    void on_navigateButton_clicked();
    //清空按钮
    void on_clearButton_clicked();
    //放大按钮
    void on_zoomInButton_clicked();
    //缩小按钮
    void on_zoomOutButton_clicked();
    //搜索按钮
    void on_searchButton_clicked();

private:
    Ui::MainWindow *ui;
    QString start_station;
    QString end_station;
    //图
    GraphView m_graph;
    //路径
    RoutePlan *m_route;
    //绘画
    DrawGraph* m_drawGraph;
};
#endif // MAINWINDOW_H
