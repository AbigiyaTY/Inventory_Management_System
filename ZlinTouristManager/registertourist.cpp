#include "registertourist.h"
#include "ui_registertourist.h"
#include "datastore.h"

#include <QDate>
#include <QJsonArray>
#include <QJsonObject>
#include <QMessageBox>
#include <QShowEvent>

RegisterTourist::RegisterTourist(QWidget *parent)
    : QDialog(parent), ui(new Ui::RegisterTourist)
{
    ui->setupUi(this);
    ui->dateVisit->setDate(QDate::currentDate());
    ui->cmbBookingStatus->addItems({tr("Confirmed"), tr("Cancelled")});
}

RegisterTourist::~RegisterTourist()
{
    delete ui;
}

bool RegisterTourist::setTouristIdForEdit(int id)
{
    editingTouristId = id;
    loadPackages();
    return loadTouristForEditing();
}

void RegisterTourist::showEvent(QShowEvent *event)
{
    QDialog::showEvent(event);
    if (editingTouristId < 0) {
        loadPackages();
        on_btnReset_clicked();
        ui->btnRegister->setText(tr("Register Tourist"));
        setWindowTitle(tr("Register Tourist for a Zlín Tour"));
    }
}

void RegisterTourist::loadPackages()
{
    const int previousId = ui->cmbChoosePackage->currentData().toInt();
    ui->cmbChoosePackage->clear();

    QString error;
    const QJsonArray records = DataStore::packages(&error);
    if (!error.isEmpty()) {
        QMessageBox::critical(this, tr("Could Not Load Packages"), error);
        return;
    }

    for (const QJsonValue &value : records) {
        const QJsonObject package = value.toObject();
        const QString name = package.value(QStringLiteral("packageName")).toString();
        const int id = package.value(QStringLiteral("id")).toInt(-1);
        ui->cmbChoosePackage->addItem(name, id);
        if (id == previousId)
            ui->cmbChoosePackage->setCurrentIndex(ui->cmbChoosePackage->count() - 1);
    }
    on_cmbChoosePackage_currentIndexChanged(ui->cmbChoosePackage->currentIndex());
}

bool RegisterTourist::loadTouristForEditing()
{
    QString error;
    const QJsonObject record = DataStore::touristById(editingTouristId, &error);
    if (!error.isEmpty()) {
        QMessageBox::critical(this, tr("Could Not Load Tourist"), error);
        return false;
    }
    if (record.isEmpty()) {
        QMessageBox::warning(this, tr("Tourist Not Found"),
                             tr("The selected tourist could not be found."));
        return false;
    }

    ui->txtFirstName->setText(record.value(QStringLiteral("firstName")).toString());
    ui->txtMiddleName->setText(record.value(QStringLiteral("middleName")).toString());
    ui->txtLastName->setText(record.value(QStringLiteral("lastName")).toString());
    ui->txtPassportNumber->setText(record.value(QStringLiteral("passportNumber")).toString());
    ui->txtContactNumber->setText(record.value(QStringLiteral("contactNumber")).toString());
    ui->txtPermanentAddress->setText(record.value(QStringLiteral("permanentAddress")).toString());

    const int packageIndex = ui->cmbChoosePackage->findData(record.value(QStringLiteral("packageId")).toInt(-1));
    ui->cmbChoosePackage->setCurrentIndex(packageIndex);
    const QDate visitDate = QDate::fromString(record.value(QStringLiteral("visitDate")).toString(), Qt::ISODate);
    ui->dateVisit->setDate(visitDate.isValid() ? visitDate : QDate::currentDate());
    ui->cmbBookingStatus->setCurrentText(record.value(QStringLiteral("bookingStatus")).toString(QStringLiteral("Confirmed")));
    ui->btnRegister->setText(tr("Save Changes"));
    setWindowTitle(tr("Edit Tourist Booking"));
    return true;
}

void RegisterTourist::on_cmbChoosePackage_currentIndexChanged(int index)
{
    ui->txtPackageDescription->clear();
    if (index < 0)
        return;

    const int packageId = ui->cmbChoosePackage->itemData(index).toInt();
    QString error;
    const QJsonObject package = DataStore::packageById(packageId, &error);
    if (!error.isEmpty()) {
        ui->txtPackageDescription->setPlainText(error);
        return;
    }

    const QString category = package.value(QStringLiteral("category")).toString();
    const QString duration = QString::number(package.value(QStringLiteral("durationHours")).toInt());
    const QString meetingPoint = package.value(QStringLiteral("meetingPoint")).toString();
    ui->txtPackageDescription->setPlainText(
        package.value(QStringLiteral("description")).toString()
        + QStringLiteral("\nCategory: ") + category
        + QStringLiteral("\nDuration: ") + duration + QStringLiteral(" hours")
        + QStringLiteral("\nMeeting point: ") + meetingPoint);
}

void RegisterTourist::on_btnRegister_clicked()
{
    const QString firstName = ui->txtFirstName->text().trimmed();
    const QString lastName = ui->txtLastName->text().trimmed();
    const int packageId = ui->cmbChoosePackage->currentData().toInt();

    if (firstName.isEmpty() || lastName.isEmpty()) {
        QMessageBox::warning(this, tr("Missing Information"),
                             tr("Please enter the tourist's first name and last name."));
        return;
    }
    if (ui->cmbChoosePackage->currentIndex() < 0 || packageId <= 0) {
        QMessageBox::warning(this, tr("No Tour Package"),
                             tr("Add a Zlín tour package before registering a tourist."));
        return;
    }
    if (!ui->dateVisit->date().isValid()) {
        QMessageBox::warning(this, tr("Invalid Visit Date"), tr("Please select a valid visit date."));
        return;
    }

    QJsonObject tourist;
    tourist.insert(QStringLiteral("firstName"), firstName);
    tourist.insert(QStringLiteral("middleName"), ui->txtMiddleName->text().trimmed());
    tourist.insert(QStringLiteral("lastName"), lastName);
    tourist.insert(QStringLiteral("passportNumber"), ui->txtPassportNumber->text().trimmed());
    tourist.insert(QStringLiteral("contactNumber"), ui->txtContactNumber->text().trimmed());
    tourist.insert(QStringLiteral("permanentAddress"), ui->txtPermanentAddress->text().trimmed());
    tourist.insert(QStringLiteral("packageId"), packageId);
    tourist.insert(QStringLiteral("visitDate"), ui->dateVisit->date().toString(Qt::ISODate));
    tourist.insert(QStringLiteral("bookingStatus"), ui->cmbBookingStatus->currentText());

    QString error;
    const bool saved = editingTouristId < 0
        ? DataStore::addTourist(tourist, &error)
        : DataStore::updateTourist(editingTouristId, tourist, &error);
    if (!saved) {
        QMessageBox::warning(this, tr("Could Not Save Tourist"), error);
        return;
    }

    QMessageBox::information(this, tr("Saved"),
        editingTouristId < 0 ? tr("Tourist registered and tour booking saved successfully.")
                             : tr("Tourist and booking information updated successfully."));
    editingTouristId = -1;
    on_btnReset_clicked();
    ui->btnRegister->setText(tr("Register Tourist"));
    setWindowTitle(tr("Register Tourist for a Zlín Tour"));
    accept();
}

void RegisterTourist::on_btnReset_clicked()
{
    ui->txtFirstName->clear();
    ui->txtMiddleName->clear();
    ui->txtLastName->clear();
    ui->txtPassportNumber->clear();
    ui->txtContactNumber->clear();
    ui->txtPermanentAddress->clear();
    ui->cmbChoosePackage->setCurrentIndex(ui->cmbChoosePackage->count() > 0 ? 0 : -1);
    ui->dateVisit->setDate(QDate::currentDate());
    ui->cmbBookingStatus->setCurrentText(tr("Confirmed"));
}
