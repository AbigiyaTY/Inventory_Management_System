#include "addpackage.h"
#include "ui_addpackage.h"
#include "datastore.h"

#include <QJsonObject>
#include <QMessageBox>
#include <QShowEvent>

AddPackage::AddPackage(QWidget *parent)
    : QDialog(parent), ui(new Ui::AddPackage)
{
    ui->setupUi(this);
    ui->cmbCategory->addItems({
        QStringLiteral("Architecture & History"),
        QStringLiteral("Nature & Family"),
        QStringLiteral("Culture & City Life"),
        QStringLiteral("Industrial Heritage"),
        QStringLiteral("Food & Local Experience"),
        QStringLiteral("Other")
    });
}

AddPackage::~AddPackage()
{
    delete ui;
}

bool AddPackage::setPackageIdForEdit(int id)
{
    QString error;
    const QJsonObject record = DataStore::packageById(id, &error);
    if (!error.isEmpty() || record.isEmpty()) {
        QMessageBox::warning(this, tr("Package Not Found"),
                             error.isEmpty() ? tr("The selected tour package could not be found.") : error);
        return false;
    }

    editingPackageId = id;
    ui->txtPackageName->setText(record.value(QStringLiteral("packageName")).toString());
    ui->cmbCategory->setCurrentText(record.value(QStringLiteral("category")).toString());
    ui->txtDescription->setPlainText(record.value(QStringLiteral("description")).toString());
    ui->txtAttractions->setPlainText(record.value(QStringLiteral("attractions")).toString());
    ui->spinDuration->setValue(record.value(QStringLiteral("durationHours")).toInt(3));
    ui->spinPrice->setValue(record.value(QStringLiteral("priceCZK")).toDouble(0.0));
    ui->txtMeetingPoint->setText(record.value(QStringLiteral("meetingPoint")).toString());
    ui->btnSave->setText(tr("Save Changes"));
    setWindowTitle(tr("Edit Zlín Tour Package"));
    return true;
}

void AddPackage::showEvent(QShowEvent *event)
{
    QDialog::showEvent(event);
    if (editingPackageId < 0) {
        on_btnReset_clicked();
        ui->btnSave->setText(tr("Save Package"));
        setWindowTitle(tr("Add Zlín Tour Package"));
    }
}

void AddPackage::on_btnSave_clicked()
{
    const QString name = ui->txtPackageName->text().trimmed();
    const QString description = ui->txtDescription->toPlainText().trimmed();
    const QString category = ui->cmbCategory->currentText().trimmed();

    if (name.isEmpty() || description.isEmpty() || category.isEmpty()) {
        QMessageBox::warning(this, tr("Missing Information"),
                             tr("Package name, category and description are required."));
        return;
    }

    QJsonObject package;
    package.insert(QStringLiteral("packageName"), name);
    package.insert(QStringLiteral("category"), category);
    package.insert(QStringLiteral("description"), description);
    package.insert(QStringLiteral("attractions"), ui->txtAttractions->toPlainText().trimmed());
    package.insert(QStringLiteral("durationHours"), ui->spinDuration->value());
    package.insert(QStringLiteral("priceCZK"), ui->spinPrice->value());
    package.insert(QStringLiteral("meetingPoint"), ui->txtMeetingPoint->text().trimmed());

    QString error;
    const bool saved = editingPackageId < 0
        ? DataStore::addPackage(package, &error)
        : DataStore::updatePackage(editingPackageId, package, &error);

    if (!saved) {
        QMessageBox::warning(this, tr("Could Not Save Package"), error);
        return;
    }

    QMessageBox::information(this, tr("Saved"),
        editingPackageId < 0 ? tr("Tour package added successfully.")
                             : tr("Tour package updated successfully."));
    editingPackageId = -1;
    on_btnReset_clicked();
    setWindowTitle(tr("Add Zlín Tour Package"));
    ui->btnSave->setText(tr("Save Package"));
    accept();
}

void AddPackage::on_btnReset_clicked()
{
    ui->txtPackageName->clear();
    ui->cmbCategory->setCurrentIndex(0);
    ui->txtDescription->clear();
    ui->txtAttractions->clear();
    ui->spinDuration->setValue(3);
    ui->spinPrice->setValue(450.0);
    ui->txtMeetingPoint->clear();
}
