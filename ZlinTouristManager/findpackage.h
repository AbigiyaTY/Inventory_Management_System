#ifndef FINDPACKAGE_H
#define FINDPACKAGE_H

#include <QDialog>

class QAction;
class QStandardItemModel;
class QShowEvent;
namespace Ui { class FindPackage; }

class FindPackage : public QDialog
{
    Q_OBJECT
public:
    explicit FindPackage(QWidget *parent = nullptr);
    ~FindPackage();

public slots:
    void refreshPackages();

protected:
    void showEvent(QShowEvent *event) override;

private slots:
    void on_btnFPackage_clicked();

private:
    void loadPackages(const QString &filter = QString(), const QString &category = QString());
    int selectedPackageId() const;
    void showSelectedPackageDetails();
    void addPackage();
    void editSelectedPackage();
    void deleteSelectedPackage();

    Ui::FindPackage *ui;
    QStandardItemModel *model;
    QAction *refreshAction = nullptr;
    QAction *editAction = nullptr;
    QAction *deleteAction = nullptr;
    QAction *detailsAction = nullptr;
    QAction *newPackageAction = nullptr;
};

#endif // FINDPACKAGE_H
