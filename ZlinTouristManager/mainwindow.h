#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

#include "addpackage.h"
#include "registertourist.h"
#include "findpackage.h"
#include "findtourist.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    void refreshAllData();
    void exportData();
    void showAbout();

    Ui::MainWindow *ui;
    AddPackage *ptrAddPackage;
    RegisterTourist *ptrRegisterTourist;
    FindPackage *ptrFindPackage;
    FindTourist *ptrFindTourist;
};

#endif // MAINWINDOW_H
