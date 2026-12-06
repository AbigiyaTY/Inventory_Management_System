#include "datastore.h"

#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonDocument>
#include <QJsonParseError>
#include <QSaveFile>
#include <QStandardPaths>

namespace {
constexpr int CurrentSchemaVersion = 2;

QJsonObject readStarterData()
{
    const QString starterPath = QDir(QCoreApplication::applicationDirPath())
                                    .filePath(QStringLiteral("data/data.json"));
    QFile starterFile(starterPath);
    if (!starterFile.open(QIODevice::ReadOnly))
        return {};

    QJsonParseError parseError;
    const QJsonDocument document = QJsonDocument::fromJson(starterFile.readAll(), &parseError);
    if (parseError.error == QJsonParseError::NoError && document.isObject())
        return document.object();
    return {};
}

}

QString DataStore::dataFilePath()
{
    return QDir(QStandardPaths::writableLocation(QStandardPaths::AppDataLocation))
        .filePath(QStringLiteral("data.json"));
}

bool DataStore::readRoot(QJsonObject &root, QString *error)
{
    if (error)
        error->clear();

    const QString path = dataFilePath();
    const QString directory = QFileInfo(path).absolutePath();
    if (!QDir().mkpath(directory)) {
        if (error) *error = QStringLiteral("Cannot create data folder: %1").arg(directory);
        return false;
    }

    if (!QFile::exists(path)) {
        root = readStarterData();
        if (root.isEmpty()) {
            root.insert(QStringLiteral("packages"), QJsonArray());
            root.insert(QStringLiteral("tourists"), QJsonArray());
        }
        root.insert(QStringLiteral("schemaVersion"), CurrentSchemaVersion);
        if (!root.value(QStringLiteral("packages")).isArray())
            root.insert(QStringLiteral("packages"), QJsonArray());
        if (!root.value(QStringLiteral("tourists")).isArray())
            root.insert(QStringLiteral("tourists"), QJsonArray());
        return writeRoot(root, error);
    }

    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) {
        if (error) *error = QStringLiteral("Cannot open %1: %2").arg(path, file.errorString());
        return false;
    }

    QJsonParseError parseError;
    const QJsonDocument document = QJsonDocument::fromJson(file.readAll(), &parseError);
    file.close();
    if (parseError.error != QJsonParseError::NoError || !document.isObject()) {
        if (error) {
            *error = QStringLiteral("The JSON data file is invalid (%1). Check or restore %2.")
                         .arg(parseError.errorString(), path);
        }
        return false;
    }

    root = document.object();
    if (!root.value(QStringLiteral("packages")).isArray())
        root.insert(QStringLiteral("packages"), QJsonArray());
    if (!root.value(QStringLiteral("tourists")).isArray())
        root.insert(QStringLiteral("tourists"), QJsonArray());

    if (root.value(QStringLiteral("schemaVersion")).toInt(0) < CurrentSchemaVersion) {
        QJsonArray packageRecords = root.value(QStringLiteral("packages")).toArray();
        QJsonArray touristRecords = root.value(QStringLiteral("tourists")).toArray();
        if (packageRecords.isEmpty()) {
            const QJsonObject starter = readStarterData();
            if (starter.value(QStringLiteral("packages")).isArray())
                packageRecords = starter.value(QStringLiteral("packages")).toArray();
        }

        for (int i = 0; i < packageRecords.size(); ++i) {
            QJsonObject package = packageRecords.at(i).toObject();
            if (!package.contains(QStringLiteral("category")))
                package.insert(QStringLiteral("category"), QStringLiteral("Other"));
            if (!package.contains(QStringLiteral("attractions")))
                package.insert(QStringLiteral("attractions"), QString());
            if (!package.contains(QStringLiteral("durationHours")))
                package.insert(QStringLiteral("durationHours"), 3);
            if (!package.contains(QStringLiteral("priceCZK"))) {
                bool amountOk = false;
                const double amount = package.value(QStringLiteral("amount")).toString().toDouble(&amountOk);
                package.insert(QStringLiteral("priceCZK"), amountOk ? amount : 0.0);
            }
            if (!package.contains(QStringLiteral("meetingPoint")))
                package.insert(QStringLiteral("meetingPoint"), QString());
            packageRecords.replace(i, package);
        }

        for (int i = 0; i < touristRecords.size(); ++i) {
            QJsonObject tourist = touristRecords.at(i).toObject();
            if (!tourist.contains(QStringLiteral("packageId"))) {
                const QString oldName = tourist.value(QStringLiteral("packageName")).toString();
                for (const QJsonValue &packageValue : packageRecords) {
                    const QJsonObject package = packageValue.toObject();
                    if (package.value(QStringLiteral("packageName")).toString() == oldName) {
                        tourist.insert(QStringLiteral("packageId"), package.value(QStringLiteral("id")).toInt());
                        break;
                    }
                }
                touristRecords.replace(i, tourist);
            }
            if (!tourist.contains(QStringLiteral("bookingStatus"))) {
                tourist.insert(QStringLiteral("bookingStatus"), QStringLiteral("Confirmed"));
                touristRecords.replace(i, tourist);
            }
            if (!tourist.contains(QStringLiteral("visitDate"))) {
                tourist.insert(QStringLiteral("visitDate"), QString());
                touristRecords.replace(i, tourist);
            }
        }

        root.insert(QStringLiteral("packages"), packageRecords);
        root.insert(QStringLiteral("tourists"), touristRecords);
        root.insert(QStringLiteral("schemaVersion"), CurrentSchemaVersion);
        if (!writeRoot(root, error))
            return false;
    }

    return true;
}

bool DataStore::writeRoot(const QJsonObject &root, QString *error)
{
    if (error)
        error->clear();

    const QString path = dataFilePath();
    const QString directory = QFileInfo(path).absolutePath();
    if (!QDir().mkpath(directory)) {
        if (error) *error = QStringLiteral("Cannot create data folder: %1").arg(directory);
        return false;
    }

    QSaveFile file(path);
    if (!file.open(QIODevice::WriteOnly)) {
        if (error) *error = QStringLiteral("Cannot write %1: %2").arg(path, file.errorString());
        return false;
    }

    const QByteArray json = QJsonDocument(root).toJson(QJsonDocument::Indented);
    if (file.write(json) != json.size()) {
        if (error) *error = QStringLiteral("Could not write all JSON data to %1.").arg(path);
        file.cancelWriting();
        return false;
    }
    if (!file.commit()) {
        if (error) *error = QStringLiteral("Could not save %1: %2").arg(path, file.errorString());
        return false;
    }
    return true;
}

int DataStore::nextId(const QJsonArray &records)
{
    int maximum = 0;
    for (const QJsonValue &value : records)
        maximum = qMax(maximum, value.toObject().value(QStringLiteral("id")).toInt());
    return maximum + 1;
}

int DataStore::packageIndexById(const QJsonArray &records, int id)
{
    for (int i = 0; i < records.size(); ++i) {
        if (records.at(i).toObject().value(QStringLiteral("id")).toInt() == id)
            return i;
    }
    return -1;
}

bool DataStore::validateUniquePackageName(const QJsonArray &records, int exceptId,
                                          const QString &name, QString *error)
{
    for (const QJsonValue &value : records) {
        const QJsonObject item = value.toObject();
        if (item.value(QStringLiteral("id")).toInt() == exceptId)
            continue;
        if (item.value(QStringLiteral("packageName")).toString().compare(
                name, Qt::CaseInsensitive) == 0) {
            if (error) *error = QStringLiteral("A tour package with this name already exists.");
            return false;
        }
    }
    return true;
}

QJsonArray DataStore::packages(QString *error)
{
    QJsonObject root;
    if (!readRoot(root, error)) return {};
    return root.value(QStringLiteral("packages")).toArray();
}

QJsonArray DataStore::tourists(QString *error)
{
    QJsonObject root;
    if (!readRoot(root, error)) return {};
    return root.value(QStringLiteral("tourists")).toArray();
}

QJsonObject DataStore::packageById(int id, QString *error)
{
    const QJsonArray records = packages(error);
    for (const QJsonValue &value : records) {
        const QJsonObject item = value.toObject();
        if (item.value(QStringLiteral("id")).toInt() == id)
            return item;
    }
    return {};
}

QJsonObject DataStore::touristById(int id, QString *error)
{
    const QJsonArray records = tourists(error);
    for (const QJsonValue &value : records) {
        const QJsonObject item = value.toObject();
        if (item.value(QStringLiteral("id")).toInt() == id)
            return item;
    }
    return {};
}

bool DataStore::addPackage(const QJsonObject &package, QString *error)
{
    QJsonObject root;
    if (!readRoot(root, error)) return false;
    QJsonArray records = root.value(QStringLiteral("packages")).toArray();
    const QString name = package.value(QStringLiteral("packageName")).toString().trimmed();
    if (name.isEmpty()) {
        if (error) *error = QStringLiteral("Package name is required.");
        return false;
    }
    if (!validateUniquePackageName(records, -1, name, error))
        return false;

    QJsonObject record = package;
    record.insert(QStringLiteral("id"), nextId(records));
    record.insert(QStringLiteral("packageName"), name);
    records.append(record);
    root.insert(QStringLiteral("packages"), records);
    return writeRoot(root, error);
}

bool DataStore::updatePackage(int id, const QJsonObject &package, QString *error)
{
    QJsonObject root;
    if (!readRoot(root, error)) return false;
    QJsonArray records = root.value(QStringLiteral("packages")).toArray();
    const int index = packageIndexById(records, id);
    if (index < 0) {
        if (error) *error = QStringLiteral("The selected tour package no longer exists.");
        return false;
    }

    const QString name = package.value(QStringLiteral("packageName")).toString().trimmed();
    if (name.isEmpty()) {
        if (error) *error = QStringLiteral("Package name is required.");
        return false;
    }
    if (!validateUniquePackageName(records, id, name, error))
        return false;

    QJsonObject updated = package;
    updated.insert(QStringLiteral("id"), id);
    updated.insert(QStringLiteral("packageName"), name);
    records.replace(index, updated);

    QJsonArray touristRecords = root.value(QStringLiteral("tourists")).toArray();
    for (int i = 0; i < touristRecords.size(); ++i) {
        QJsonObject tourist = touristRecords.at(i).toObject();
        if (tourist.value(QStringLiteral("packageId")).toInt() == id) {
            tourist.insert(QStringLiteral("packageName"), name);
            touristRecords.replace(i, tourist);
        }
    }

    root.insert(QStringLiteral("packages"), records);
    root.insert(QStringLiteral("tourists"), touristRecords);
    return writeRoot(root, error);
}

bool DataStore::deletePackage(int id, QString *error)
{
    QJsonObject root;
    if (!readRoot(root, error)) return false;
    const QJsonArray packageRecords = root.value(QStringLiteral("packages")).toArray();
    if (packageIndexById(packageRecords, id) < 0) {
        if (error) *error = QStringLiteral("The selected tour package no longer exists.");
        return false;
    }

    const QJsonArray touristRecords = root.value(QStringLiteral("tourists")).toArray();
    for (const QJsonValue &value : touristRecords) {
        if (value.toObject().value(QStringLiteral("packageId")).toInt(-1) == id) {
            if (error) {
                *error = QStringLiteral("This package has tourist bookings. Reassign or delete "
                                        "those tourist records before deleting the package.");
            }
            return false;
        }
    }

    QJsonArray updated;
    for (const QJsonValue &value : packageRecords) {
        if (value.toObject().value(QStringLiteral("id")).toInt() != id)
            updated.append(value);
    }
    root.insert(QStringLiteral("packages"), updated);
    return writeRoot(root, error);
}

bool DataStore::addTourist(const QJsonObject &tourist, QString *error)
{
    QJsonObject root;
    if (!readRoot(root, error)) return false;
    QJsonArray records = root.value(QStringLiteral("tourists")).toArray();
    const QJsonArray packageRecords = root.value(QStringLiteral("packages")).toArray();

    const int packageId = tourist.value(QStringLiteral("packageId")).toInt(-1);
    const int packageIndex = packageIndexById(packageRecords, packageId);
    if (packageIndex < 0) {
        if (error) *error = QStringLiteral("Choose a valid tour package before registering the tourist.");
        return false;
    }

    QJsonObject record = tourist;
    record.insert(QStringLiteral("id"), nextId(records));
    record.insert(QStringLiteral("packageId"), packageId);
    record.insert(QStringLiteral("packageName"),
                  packageRecords.at(packageIndex).toObject().value(QStringLiteral("packageName")).toString());
    record.insert(QStringLiteral("bookingStatus"),
                  tourist.value(QStringLiteral("bookingStatus")).toString(QStringLiteral("Confirmed")));
    records.append(record);
    root.insert(QStringLiteral("tourists"), records);
    return writeRoot(root, error);
}

bool DataStore::updateTourist(int id, const QJsonObject &tourist, QString *error)
{
    QJsonObject root;
    if (!readRoot(root, error)) return false;
    QJsonArray records = root.value(QStringLiteral("tourists")).toArray();
    const int index = [&records, id]() {
        for (int i = 0; i < records.size(); ++i) {
            if (records.at(i).toObject().value(QStringLiteral("id")).toInt() == id)
                return i;
        }
        return -1;
    }();
    if (index < 0) {
        if (error) *error = QStringLiteral("The selected tourist no longer exists.");
        return false;
    }

    const QJsonArray packageRecords = root.value(QStringLiteral("packages")).toArray();
    const int packageId = tourist.value(QStringLiteral("packageId")).toInt(-1);
    const int packageIndex = packageIndexById(packageRecords, packageId);
    if (packageIndex < 0) {
        if (error) *error = QStringLiteral("Choose a valid tour package before saving the tourist.");
        return false;
    }

    QJsonObject updated = tourist;
    updated.insert(QStringLiteral("id"), id);
    updated.insert(QStringLiteral("packageId"), packageId);
    updated.insert(QStringLiteral("packageName"),
                    packageRecords.at(packageIndex).toObject().value(QStringLiteral("packageName")).toString());
    records.replace(index, updated);
    root.insert(QStringLiteral("tourists"), records);
    return writeRoot(root, error);
}

bool DataStore::deleteTourist(int id, QString *error)
{
    QJsonObject root;
    if (!readRoot(root, error)) return false;
    const QJsonArray records = root.value(QStringLiteral("tourists")).toArray();
    QJsonArray updated;
    bool found = false;
    for (const QJsonValue &value : records) {
        if (value.toObject().value(QStringLiteral("id")).toInt() == id)
            found = true;
        else
            updated.append(value);
    }
    if (!found) {
        if (error) *error = QStringLiteral("The selected tourist no longer exists.");
        return false;
    }
    root.insert(QStringLiteral("tourists"), updated);
    return writeRoot(root, error);
}

bool DataStore::setBookingStatus(int id, const QString &status, QString *error)
{
    QJsonObject root;
    if (!readRoot(root, error)) return false;
    QJsonArray records = root.value(QStringLiteral("tourists")).toArray();
    for (int i = 0; i < records.size(); ++i) {
        QJsonObject tourist = records.at(i).toObject();
        if (tourist.value(QStringLiteral("id")).toInt() == id) {
            tourist.insert(QStringLiteral("bookingStatus"), status);
            records.replace(i, tourist);
            root.insert(QStringLiteral("tourists"), records);
            return writeRoot(root, error);
        }
    }
    if (error) *error = QStringLiteral("The selected booking no longer exists.");
    return false;
}

bool DataStore::exportToFile(const QString &destinationPath, QString *error)
{
    QJsonObject root;
    if (!readRoot(root, error)) return false;

    QSaveFile file(destinationPath);
    if (!file.open(QIODevice::WriteOnly)) {
        if (error) *error = QStringLiteral("Cannot create export file: %1").arg(file.errorString());
        return false;
    }
    const QByteArray json = QJsonDocument(root).toJson(QJsonDocument::Indented);
    if (file.write(json) != json.size() || !file.commit()) {
        if (error) *error = QStringLiteral("Could not finish exporting the JSON file: %1").arg(file.errorString());
        file.cancelWriting();
        return false;
    }
    return true;
}
