#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "datastore.h"

#include <QAction>
#include <QFileDialog>
#include <QJsonArray>
#include <QKeySequence>
#include <QMenu>
#include <QMenuBar>
#include <QMessageBox>
#include <QStatusBar>
#include <QStyle>
#include <QToolBar>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , ptrAddPackage(new AddPackage(this))
    , ptrRegisterTourist(new RegisterTourist(this))
    , ptrFindPackage(new FindPackage(this))
    , ptrFindTourist(new FindTourist(this))
{
    ui->setupUi(this);
    setWindowTitle(tr("Zlín Tourism Management System"));


    QMenu *fileMenu = menuBar()->addMenu(tr("&File"));
    QMenu *actionsMenu = menuBar()->addMenu(tr("&Actions"));
    QMenu *helpMenu = menuBar()->addMenu(tr("&Help"));

    QAction *addPackageAction = new QAction(
        style()->standardIcon(QStyle::SP_FileDialogNewFolder),
        tr("Add Tour Package"), this);
    addPackageAction->setShortcut(QKeySequence(QStringLiteral("Ctrl+N")));

    QAction *registerTouristAction = new QAction(
        style()->standardIcon(QStyle::SP_ComputerIcon),
        tr("New Booking / Register Tourist"), this);


    registerTouristAction->setShortcuts({
        QKeySequence(QStringLiteral("Ctrl+B")),
        QKeySequence(QStringLiteral("Ctrl+R"))
    });

    QAction *findPackagesAction = new QAction(
        style()->standardIcon(QStyle::SP_FileDialogContentsView),
        tr("Find Tour Packages"), this);
    findPackagesAction->setShortcut(QKeySequence(QStringLiteral("Ctrl+F")));

    QAction *findTouristsAction = new QAction(
        style()->standardIcon(QStyle::SP_DirOpenIcon),
        tr("Find Tourists / Bookings"), this);

    findTouristsAction->setShortcut(QKeySequence(QStringLiteral("Ctrl+T")));

    QAction *refreshAction = new QAction(
        style()->standardIcon(QStyle::SP_BrowserReload),
        tr("Refresh All Data"), this);
    refreshAction->setShortcut(QKeySequence(QStringLiteral("F5")));

    QAction *exportAction = new QAction(
        style()->standardIcon(QStyle::SP_DialogSaveButton),
        tr("Export Data as JSON..."), this);

    QAction *exitAction = new QAction(tr("Exit"), this);
    exitAction->setShortcut(QKeySequence(QStringLiteral("Ctrl+Q")));

    QAction *aboutAction = new QAction(tr("About"), this);

    fileMenu->addAction(exportAction);
    fileMenu->addSeparator();
    fileMenu->addAction(exitAction);
    actionsMenu->addAction(addPackageAction);
    actionsMenu->addAction(registerTouristAction);
    actionsMenu->addSeparator();
    actionsMenu->addAction(findPackagesAction);
    actionsMenu->addAction(findTouristsAction);
    actionsMenu->addSeparator();
    actionsMenu->addAction(refreshAction);
    helpMenu->addAction(aboutAction);

    QToolBar *quickActions = addToolBar(tr("Quick Actions"));
    quickActions->setMovable(false);
    quickActions->addAction(addPackageAction);
    quickActions->addAction(registerTouristAction);
    quickActions->addSeparator();
    quickActions->addAction(findPackagesAction);
    quickActions->addAction(findTouristsAction);
    quickActions->addSeparator();
    quickActions->addAction(refreshAction);
    quickActions->addAction(exportAction);

    connect(addPackageAction, &QAction::triggered, ptrAddPackage, &QDialog::show);
    connect(registerTouristAction, &QAction::triggered, ptrRegisterTourist, &QDialog::show);
    connect(findPackagesAction, &QAction::triggered, ptrFindPackage, &QDialog::show);
    connect(findTouristsAction, &QAction::triggered, ptrFindTourist, &QDialog::show);
    connect(refreshAction, &QAction::triggered, this, &MainWindow::refreshAllData);
    connect(exportAction, &QAction::triggered, this, &MainWindow::exportData);
    connect(exitAction, &QAction::triggered, this, &QWidget::close);
    connect(aboutAction, &QAction::triggered, this, &MainWindow::showAbout);

    connect(ui->btnAddPackage, &QPushButton::clicked, addPackageAction, &QAction::trigger);
    connect(ui->btnRegisterTourist, &QPushButton::clicked, registerTouristAction, &QAction::trigger);
    connect(ui->btnFindPackage, &QPushButton::clicked, findPackagesAction, &QAction::trigger);
    connect(ui->btnFindTourist, &QPushButton::clicked, findTouristsAction, &QAction::trigger);

    statusBar()->showMessage(tr("Ready — manage Zlín tour packages and tourist bookings"));
    refreshAllData();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::refreshAllData()
{
    QString error;
    const QJsonArray packages = DataStore::packages(&error);
    if (!error.isEmpty()) {
        QMessageBox::critical(this, tr("Data Error"), error);
        return;
    }
    const QJsonArray tourists = DataStore::tourists(&error);
    if (!error.isEmpty()) {
        QMessageBox::critical(this, tr("Data Error"), error);
        return;
    }

    if (ptrFindPackage->isVisible())
        ptrFindPackage->refreshPackages();
    if (ptrFindTourist->isVisible())
        ptrFindTourist->refreshTourists();

    int confirmedBookings = 0;
    for (const QJsonValue &value : tourists) {
        if (value.toObject().value(QStringLiteral("bookingStatus")).toString(
                QStringLiteral("Confirmed")) == QStringLiteral("Confirmed"))
            ++confirmedBookings;
    }
    ui->lblPackageCount->setText(QString::number(packages.size()));
    ui->lblTouristCount->setText(QString::number(tourists.size()));
    ui->lblBookingCount->setText(QString::number(confirmedBookings));

    statusBar()->showMessage(tr("Data refreshed — %1 tour package(s), %2 tourist booking(s)")
                                 .arg(packages.size()).arg(tourists.size()), 6000);
}

void MainWindow::exportData()
{
    const QString suggestedName = QStringLiteral("zlin-tourism-data.json");
    const QString path = QFileDialog::getSaveFileName(
        this, tr("Export Tourism Data"), suggestedName, tr("JSON files (*.json)"));
    if (path.isEmpty())
        return;

    QString error;
    if (!DataStore::exportToFile(path, &error)) {
        QMessageBox::critical(this, tr("Export Failed"), error);
        return;
    }
    statusBar()->showMessage(tr("Tourism data exported to %1").arg(path), 7000);
    QMessageBox::information(this, tr("Export Complete"),
                             tr("Packages and tourist bookings were exported successfully."));
}

void MainWindow::showAbout()
{
    QMessageBox::about(this, tr("About Zlín Tourism Management System"),
        tr("<h3>Zlín Tourism Management System</h3>"
           "<p>A desktop application for managing tourism packages, registering visitors "
           "and managing their bookings in Zlín, Czech Republic.</p>"));
}
