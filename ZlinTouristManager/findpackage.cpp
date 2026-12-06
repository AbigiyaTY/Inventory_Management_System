#include "findpackage.h"
#include "ui_findpackage.h"
#include "addpackage.h"
#include "datastore.h"

#include <QAction>
#include <QKeySequence>
#include <QStringList>
#include <QAbstractItemView>
#include <QHeaderView>
#include <QJsonArray>
#include <QJsonObject>
#include <QMessageBox>
#include <QShowEvent>
#include <QStandardItemModel>

FindPackage::FindPackage(QWidget *parent)
    : QDialog(parent), ui(new Ui::FindPackage), model(new QStandardItemModel(this))
{
    ui->setupUi(this);
    ui->cmbCategory->addItem(tr("All categories"), QString());
    const QStringList categories = {
        QStringLiteral("Architecture & History"),
        QStringLiteral("Nature & Family"),
        QStringLiteral("Culture & City Life"),
        QStringLiteral("Industrial Heritage"),
        QStringLiteral("Food & Local Experience"),
        QStringLiteral("Other")
    };
    for (const QString &category : categories)
        ui->cmbCategory->addItem(category, category);

    ui->tableView->setModel(model);
    ui->tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableView->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableView->setSortingEnabled(true);
    ui->tableView->verticalHeader()->setVisible(false);

    refreshAction = new QAction(tr("Refresh packages"), this);
    refreshAction->setShortcut(QKeySequence(QStringLiteral("F5")));
    refreshAction->setShortcutContext(Qt::WidgetWithChildrenShortcut);
    addAction(refreshAction);
    connect(refreshAction, &QAction::triggered, this, &FindPackage::refreshPackages);
    connect(ui->btnRefresh, &QPushButton::clicked, refreshAction, &QAction::trigger);

    newPackageAction = new QAction(tr("Add tour package"), this);
    newPackageAction->setShortcut(QKeySequence(QStringLiteral("Ctrl+N")));
    newPackageAction->setShortcutContext(Qt::WidgetWithChildrenShortcut);
    this->addAction(newPackageAction);
    connect(newPackageAction, &QAction::triggered, this, &FindPackage::addPackage);
    connect(ui->btnAddPackage, &QPushButton::clicked, newPackageAction, &QAction::trigger);

    editAction = new QAction(tr("Edit selected package"), this);
    editAction->setShortcut(QKeySequence(QStringLiteral("Ctrl+E")));
    editAction->setShortcutContext(Qt::WidgetWithChildrenShortcut);
    this->addAction(editAction);
    connect(editAction, &QAction::triggered, this, &FindPackage::editSelectedPackage);
    connect(ui->btnEditPackage, &QPushButton::clicked, editAction, &QAction::trigger);

    deleteAction = new QAction(tr("Delete selected package"), this);
    deleteAction->setShortcut(QKeySequence(QStringLiteral("Ctrl+Shift+Delete")));
    deleteAction->setShortcutContext(Qt::WidgetWithChildrenShortcut);
    this->addAction(deleteAction);
    connect(deleteAction, &QAction::triggered, this, &FindPackage::deleteSelectedPackage);
    connect(ui->btnDeletePackage, &QPushButton::clicked, deleteAction, &QAction::trigger);

    detailsAction = new QAction(tr("View package details"), this);
    detailsAction->setShortcut(QKeySequence(QStringLiteral("Ctrl+I")));
    detailsAction->setShortcutContext(Qt::WidgetWithChildrenShortcut);
    this->addAction(detailsAction);
    connect(detailsAction, &QAction::triggered, this, &FindPackage::showSelectedPackageDetails);
    connect(ui->btnViewDetails, &QPushButton::clicked, detailsAction, &QAction::trigger);
    connect(ui->txtPackageName, &QLineEdit::returnPressed, this, &FindPackage::on_btnFPackage_clicked);
    connect(ui->tableView, &QTableView::doubleClicked, detailsAction, &QAction::trigger);
}

FindPackage::~FindPackage()
{
    delete ui;
}

void FindPackage::showEvent(QShowEvent *event)
{
    QDialog::showEvent(event);
    refreshPackages();
}

void FindPackage::refreshPackages()
{
    loadPackages(ui->txtPackageName->text().trimmed(), ui->cmbCategory->currentData().toString());
}

void FindPackage::on_btnFPackage_clicked()
{
    refreshPackages();
}

void FindPackage::loadPackages(const QString &filter, const QString &category)
{
    model->clear();
    model->setHorizontalHeaderLabels({tr("ID"), tr("Package name"), tr("Category"),
                                      tr("Duration"), tr("Sample price (CZK)"), tr("Meeting point")});

    QString error;
    const QJsonArray records = DataStore::packages(&error);
    if (!error.isEmpty()) {
        ui->lblSearchStatus->setText(tr("Could not load packages: %1").arg(error));
        QMessageBox::critical(this, tr("Could Not Load Packages"), error);
        return;
    }

    int shown = 0;
    for (const QJsonValue &value : records) {
        const QJsonObject package = value.toObject();
        const QString name = package.value(QStringLiteral("packageName")).toString();
        const QString packageCategory = package.value(QStringLiteral("category")).toString();
        const QString searchableText = name + QLatin1Char(' ') + packageCategory + QLatin1Char(' ')
            + package.value(QStringLiteral("description")).toString()
            + QLatin1Char(' ') + package.value(QStringLiteral("attractions")).toString()
            + QLatin1Char(' ') + package.value(QStringLiteral("meetingPoint")).toString();

        if (!filter.isEmpty() && !searchableText.contains(filter, Qt::CaseInsensitive))
            continue;
        if (!category.isEmpty() && packageCategory.compare(category, Qt::CaseInsensitive) != 0)
            continue;

        const int duration = package.value(QStringLiteral("durationHours")).toInt();
        const double price = package.value(QStringLiteral("priceCZK")).toDouble();
        QList<QStandardItem *> row;
        row << new QStandardItem(QString::number(package.value(QStringLiteral("id")).toInt()))
            << new QStandardItem(name)
            << new QStandardItem(packageCategory)
            << new QStandardItem(tr("%1 hours").arg(duration))
            << new QStandardItem(QString::number(price, 'f', 0))
            << new QStandardItem(package.value(QStringLiteral("meetingPoint")).toString());
        model->appendRow(row);
        ++shown;
    }

    ui->tableView->setColumnHidden(0, true);
    ui->tableView->resizeColumnsToContents();
    ui->tableView->horizontalHeader()->setStretchLastSection(true);

    if (shown == 0) {
        if (records.isEmpty() && filter.isEmpty() && category.isEmpty())
            ui->lblSearchStatus->setText(tr("No tour packages are available yet. Choose ‘Add Package’ to create your first Zlín tour."));
        else if (!filter.isEmpty())
            ui->lblSearchStatus->setText(tr("No packages found matching ‘%1’. Try another name or add a new package.").arg(filter));
        else if (!category.isEmpty())
            ui->lblSearchStatus->setText(tr("No packages are available in the ‘%1’ category.").arg(category));
        else
            ui->lblSearchStatus->setText(tr("No tour packages match the selected filters."));
    } else {
        ui->lblSearchStatus->setText(tr("Showing %1 tour package(s). Select a row to view, edit or delete it.").arg(shown));
    }
}

int FindPackage::selectedPackageId() const
{
    const QModelIndex current = ui->tableView->currentIndex();
    if (!current.isValid() || !model->item(current.row(), 0))
        return -1;
    return model->item(current.row(), 0)->text().toInt();
}

void FindPackage::addPackage()
{
    AddPackage dialog(this);
    if (dialog.exec() == QDialog::Accepted)
        refreshPackages();
}

void FindPackage::editSelectedPackage()
{
    const int id = selectedPackageId();
    if (id < 0) {
        QMessageBox::information(this, tr("Select a Package"), tr("Select a tour package row first."));
        return;
    }

    AddPackage dialog(this);
    if (!dialog.setPackageIdForEdit(id))
        return;
    if (dialog.exec() == QDialog::Accepted)
        refreshPackages();
}

void FindPackage::deleteSelectedPackage()
{
    const int id = selectedPackageId();
    if (id < 0) {
        QMessageBox::information(this, tr("Select a Package"), tr("Select a tour package row first."));
        return;
    }

    const QString name = model->item(ui->tableView->currentIndex().row(), 1)->text();
    const auto answer = QMessageBox::question(
        this, tr("Delete Tour Package"),
        tr("Delete ‘%1’? This operation cannot be undone.").arg(name),
        QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
    if (answer != QMessageBox::Yes)
        return;

    QString error;
    if (!DataStore::deletePackage(id, &error)) {
        QMessageBox::warning(this, tr("Could Not Delete Package"), error);
        return;
    }
    QMessageBox::information(this, tr("Deleted"), tr("Tour package deleted successfully."));
    refreshPackages();
}

void FindPackage::showSelectedPackageDetails()
{
    const int id = selectedPackageId();
    if (id < 0) {
        QMessageBox::information(this, tr("Select a Package"), tr("Select a tour package row first."));
        return;
    }

    QString error;
    const QJsonObject package = DataStore::packageById(id, &error);
    if (!error.isEmpty() || package.isEmpty()) {
        QMessageBox::warning(this, tr("Package Details"), error.isEmpty() ? tr("Package not found.") : error);
        return;
    }

    const QString details = tr("%1\n\nCategory: %2\nDuration: %3 hours\nSample price: %4 CZK\nMeeting point: %5\n\nDescription:\n%6\n\nAttractions:\n%7")
        .arg(package.value(QStringLiteral("packageName")).toString())
        .arg(package.value(QStringLiteral("category")).toString())
        .arg(package.value(QStringLiteral("durationHours")).toInt())
        .arg(package.value(QStringLiteral("priceCZK")).toDouble(), 0, 'f', 0)
        .arg(package.value(QStringLiteral("meetingPoint")).toString())
        .arg(package.value(QStringLiteral("description")).toString())
        .arg(package.value(QStringLiteral("attractions")).toString());
    QMessageBox::information(this, tr("Tour Package Details"), details);
}
