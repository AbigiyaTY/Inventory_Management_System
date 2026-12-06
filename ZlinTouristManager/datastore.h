#ifndef DATASTORE_H
#define DATASTORE_H

#include <QJsonArray>
#include <QJsonObject>
#include <QString>

class DataStore
{
public:
    static QString dataFilePath();

    static QJsonArray packages(QString *error = nullptr);
    static QJsonArray tourists(QString *error = nullptr);
    static QJsonObject packageById(int id, QString *error = nullptr);
    static QJsonObject touristById(int id, QString *error = nullptr);

    static bool addPackage(const QJsonObject &package, QString *error = nullptr);
    static bool updatePackage(int id, const QJsonObject &package, QString *error = nullptr);
    static bool deletePackage(int id, QString *error = nullptr);

    static bool addTourist(const QJsonObject &tourist, QString *error = nullptr);
    static bool updateTourist(int id, const QJsonObject &tourist, QString *error = nullptr);
    static bool deleteTourist(int id, QString *error = nullptr);
    static bool setBookingStatus(int id, const QString &status, QString *error = nullptr);

    static bool exportToFile(const QString &destinationPath, QString *error = nullptr);

private:
    static bool readRoot(QJsonObject &root, QString *error);
    static bool writeRoot(const QJsonObject &root, QString *error);
    static int nextId(const QJsonArray &records);
    static int packageIndexById(const QJsonArray &records, int id);
    static bool validateUniquePackageName(const QJsonArray &records, int exceptId,
                                          const QString &name, QString *error);
};

#endif // DATASTORE_H
