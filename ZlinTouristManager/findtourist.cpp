#include "findtourist.h"
#include "ui_findtourist.h"
#include "registertourist.h"
#include "datastore.h"

#include <QAction>
#include <QDate>
#include <QAbstractItemView>
#include <QHeaderView>
#include <QJsonArray>
#include <QJsonObject>
#include <QKeySequence>
#include <QMessageBox>
#include <QShowEvent>
#include <QStandardItemModel>

FindTourist::FindTourist(QWidget *parent)
    : QDialog(parent), ui(new Ui::FindTourist), model(new QStandardItemModel(this))
{
    ui->setupUi(this);
    ui->cmbBookingStatus->addItem(tr("All statuses"), QString());
    ui->cmbBookingStatus->addItem(tr("Confirmed"), QStringLiteral("Confirmed"));
    ui->cmbBookingStatus->addItem(tr("Cancelled"), QStringLiteral("Cancelled"));

    ui->tableView->setModel(model);
    ui->tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableView->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableView->setSortingEnabled(true);
    ui->tableView->verticalHeader()->setVisible(false);

    refreshAction = new QAction(tr("Refresh tourists and bookings"), this);
    refreshAction->setShortcut(QKeySequence(QStringLiteral("F5")));
    refreshAction->setShortcutContext(Qt::WidgetWithChildrenShortcut);
    addAction(refreshAction);
    connect(refreshAction, &QAction::triggered, this, &FindTourist::refreshTourists);
    connect(ui->btnRefresh, &QPushButton::clicked, refreshAction, &QAction::trigger);

    registerAction = new QAction(tr("Register tourist"), this);
    registerAction->setShortcut(QKeySequence(QStringLiteral("Ctrl+N")));
    registerAction->setShortcutContext(Qt::WidgetWithChildrenShortcut);
    addAction(registerAction);
    connect(registerAction, &QAction::triggered, this, &FindTourist::registerTourist);
    connect(ui->btnRegisterTourist, &QPushButton::clicked, registerAction, &QAction::trigger);

    editAction = new QAction(tr("Edit selected tourist"), this);
    editAction->setShortcut(QKeySequence(QStringLiteral("Ctrl+E")));
    editAction->setShortcutContext(Qt::WidgetWithChildrenShortcut);
    addAction(editAction);
    connect(editAction, &QAction::triggered, this, &FindTourist::editTourist);
    connect(ui->btnEditTourist, &QPushButton::clicked, editAction, &QAction::trigger);

    deleteAction = new QAction(tr("Delete selected tourist"), this);
    deleteAction->setShortcut(QKeySequence(QStringLiteral("Ctrl+Shift+Delete")));
    deleteAction->setShortcutContext(Qt::WidgetWithChildrenShortcut);
    addAction(deleteAction);
    connect(deleteAction, &QAction::triggered, this, &FindTourist::deleteTourist);
    connect(ui->btnDeleteTourist, &QPushButton::clicked, deleteAction, &QAction::trigger);

    detailsAction = new QAction(tr("View selected tourist details"), this);
    detailsAction->setShortcut(QKeySequence(QStringLiteral("Ctrl+I")));
    detailsAction->setShortcutContext(Qt::WidgetWithChildrenShortcut);
    addAction(detailsAction);
    connect(detailsAction, &QAction::triggered, this, &FindTourist::viewTouristDetails);
    connect(ui->btnViewDetails, &QPushButton::clicked, detailsAction, &QAction::trigger);

    cancelBookingAction = new QAction(tr("Cancel selected booking"), this);
    cancelBookingAction->setShortcut(QKeySequence(QStringLiteral("Ctrl+Shift+C")));
    cancelBookingAction->setShortcutContext(Qt::WidgetWithChildrenShortcut);
    addAction(cancelBookingAction);
    connect(cancelBookingAction, &QAction::triggered, this, &FindTourist::cancelBooking);
    connect(ui->btnCancelBooking, &QPushButton::clicked, cancelBookingAction, &QAction::trigger);

    connect(ui->txtTouristName, &QLineEdit::returnPressed, this, &FindTourist::on_btnFind_clicked);
    connect(ui->tableView, &QTableView::doubleClicked, detailsAction, &QAction::trigger);
}

FindTourist::~FindTourist()
{
    delete ui;
}

void FindTourist::showEvent(QShowEvent *event)
{
    QDialog::showEvent(event);
    refreshTourists();
}

void FindTourist::refreshTourists()
{
    loadTourists(ui->txtTouristName->text().trimmed(), ui->cmbBookingStatus->currentData().toString());
}

void FindTourist::on_btnFind_clicked()
{
    refreshTourists();
}

void FindTourist::loadTourists(const QString &filter, const QString &status)
{
    model->clear();
    model->setHorizontalHeaderLabels({tr("ID"), tr("Tourist"), tr("Tour package"),
                                      tr("Visit date"), tr("Booking status"),
                                      tr("Contact number"), tr("Passport / ID")});

    QString error;
    const QJsonArray records = DataStore::tourists(&error);
    if (!error.isEmpty()) {
        ui->lblSearchStatus->setText(tr("Could not load tourist records: %1").arg(error));
        QMessageBox::critical(this, tr("Could Not Load Tourists"), error);
        return;
    }

    int shown = 0;
    for (const QJsonValue &value : records) {
        const QJsonObject tourist = value.toObject();
        const QString first = tourist.value(QStringLiteral("firstName")).toString();
        const QString middle = tourist.value(QStringLiteral("middleName")).toString();
        const QString last = tourist.value(QStringLiteral("lastName")).toString();
        const QString fullName = (first + QLatin1Char(' ') + middle + QLatin1Char(' ') + last).simplified();
        const QString packageName = tourist.value(QStringLiteral("packageName")).toString();
        const QString passport = tourist.value(QStringLiteral("passportNumber")).toString();
        const QString bookingStatus = tourist.value(QStringLiteral("bookingStatus")).toString(QStringLiteral("Confirmed"));
        const QString searchableText = fullName + QLatin1Char(' ') + packageName + QLatin1Char(' ') + passport;

        if (!filter.isEmpty() && !searchableText.contains(filter, Qt::CaseInsensitive))
            continue;
        if (!status.isEmpty() && bookingStatus.compare(status, Qt::CaseInsensitive) != 0)
            continue;

        const QString isoDate = tourist.value(QStringLiteral("visitDate")).toString();
        const QDate visitDate = QDate::fromString(isoDate, Qt::ISODate);
        const QString dateText = visitDate.isValid() ? visitDate.toString(QStringLiteral("dd.MM.yyyy")) : QString();
        QList<QStandardItem *> row;
        row << new QStandardItem(QString::number(tourist.value(QStringLiteral("id")).toInt()))
            << new QStandardItem(fullName)
            << new QStandardItem(packageName)
            << new QStandardItem(dateText)
            << new QStandardItem(bookingStatus)
            << new QStandardItem(tourist.value(QStringLiteral("contactNumber")).toString())
            << new QStandardItem(passport);
        model->appendRow(row);
        ++shown;
    }

    ui->tableView->setColumnHidden(0, true);
    ui->tableView->resizeColumnsToContents();
    ui->tableView->horizontalHeader()->setStretchLastSection(true);

    if (shown == 0) {
        if (records.isEmpty() && filter.isEmpty() && status.isEmpty())
            ui->lblSearchStatus->setText(tr("No tourists are registered yet. Choose ‘Register Tourist’ to create the first booking."));
        else if (!filter.isEmpty())
            ui->lblSearchStatus->setText(tr("No tourists or bookings found matching ‘%1’. Try another search.").arg(filter));
        else if (!status.isEmpty())
            ui->lblSearchStatus->setText(tr("No bookings have the status ‘%1’.").arg(status));
        else
            ui->lblSearchStatus->setText(tr("No tourist records match the selected filters."));
    } else {
        ui->lblSearchStatus->setText(tr("Showing %1 tourist booking(s). Select a row to view, edit or manage its booking.").arg(shown));
    }
}

int FindTourist::selectedTouristId() const
{
    const QModelIndex current = ui->tableView->currentIndex();
    if (!current.isValid() || !model->item(current.row(), 0))
        return -1;
    return model->item(current.row(), 0)->text().toInt();
}

void FindTourist::registerTourist()
{
    RegisterTourist dialog(this);
    if (dialog.exec() == QDialog::Accepted)
        refreshTourists();
}

void FindTourist::editTourist()
{
    const int id = selectedTouristId();
    if (id < 0) {
        QMessageBox::information(this, tr("Select a Tourist"), tr("Select a tourist booking row first."));
        return;
    }

    RegisterTourist dialog(this);
    if (!dialog.setTouristIdForEdit(id))
        return;
    if (dialog.exec() == QDialog::Accepted)
        refreshTourists();
}

void FindTourist::deleteTourist()
{
    const int id = selectedTouristId();
    if (id < 0) {
        QMessageBox::information(this, tr("Select a Tourist"), tr("Select a tourist row first."));
        return;
    }

    const QString name = model->item(ui->tableView->currentIndex().row(), 1)->text();
    const auto answer = QMessageBox::question(
        this, tr("Delete Tourist"),
        tr("Delete the tourist record for ‘%1’? This also removes the associated booking.").arg(name),
        QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
    if (answer != QMessageBox::Yes)
        return;

    QString error;
    if (!DataStore::deleteTourist(id, &error)) {
        QMessageBox::warning(this, tr("Could Not Delete Tourist"), error);
        return;
    }
    QMessageBox::information(this, tr("Deleted"), tr("Tourist and booking record deleted."));
    refreshTourists();
}

void FindTourist::viewTouristDetails()
{
    const int id = selectedTouristId();
    if (id < 0) {
        QMessageBox::information(this, tr("Select a Tourist"), tr("Select a tourist row first."));
        return;
    }

    QString error;
    const QJsonObject tourist = DataStore::touristById(id, &error);
    if (!error.isEmpty() || tourist.isEmpty()) {
        QMessageBox::warning(this, tr("Tourist Details"), error.isEmpty() ? tr("Tourist not found.") : error);
        return;
    }

    const QString fullName = (tourist.value(QStringLiteral("firstName")).toString() + QLatin1Char(' ')
        + tourist.value(QStringLiteral("middleName")).toString() + QLatin1Char(' ')
        + tourist.value(QStringLiteral("lastName")).toString()).simplified();
    const QDate date = QDate::fromString(tourist.value(QStringLiteral("visitDate")).toString(), Qt::ISODate);
    const QString dateText = date.isValid() ? date.toString(QStringLiteral("dd.MM.yyyy")) : tr("Not specified");
    const QString details = tr("Tourist: %1\nPassport / ID: %2\nPhone: %3\nAddress / country: %4\n\nTour package: %5\nVisit date: %6\nBooking status: %7")
        .arg(fullName)
        .arg(tourist.value(QStringLiteral("passportNumber")).toString())
        .arg(tourist.value(QStringLiteral("contactNumber")).toString())
        .arg(tourist.value(QStringLiteral("permanentAddress")).toString())
        .arg(tourist.value(QStringLiteral("packageName")).toString())
        .arg(dateText)
        .arg(tourist.value(QStringLiteral("bookingStatus")).toString(QStringLiteral("Confirmed")));
    QMessageBox::information(this, tr("Tourist and Booking Details"), details);
}

void FindTourist::cancelBooking()
{
    const int id = selectedTouristId();
    if (id < 0) {
        QMessageBox::information(this, tr("Select a Booking"), tr("Select a tourist booking row first."));
        return;
    }

    QString error;
    const QJsonObject tourist = DataStore::touristById(id, &error);
    if (!error.isEmpty() || tourist.isEmpty()) {
        QMessageBox::warning(this, tr("Booking Not Found"), error.isEmpty() ? tr("Booking not found.") : error);
        return;
    }
    if (tourist.value(QStringLiteral("bookingStatus")).toString() == QStringLiteral("Cancelled")) {
        QMessageBox::information(this, tr("Already Cancelled"),
                                 tr("This booking is already cancelled. You can change its status using Edit Selected."));
        return;
    }

    const auto answer = QMessageBox::question(
        this, tr("Cancel Booking"),
        tr("Cancel the booking for %1? The tourist record will be kept.")
            .arg(tourist.value(QStringLiteral("firstName")).toString() + QLatin1Char(' ')
                 + tourist.value(QStringLiteral("lastName")).toString()),
        QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
    if (answer != QMessageBox::Yes)
        return;

    if (!DataStore::setBookingStatus(id, QStringLiteral("Cancelled"), &error)) {
        QMessageBox::warning(this, tr("Could Not Cancel Booking"), error);
        return;
    }
    QMessageBox::information(this, tr("Booking Cancelled"), tr("The booking status has been changed to Cancelled."));
    refreshTourists();
}
