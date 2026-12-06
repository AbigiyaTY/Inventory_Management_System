#ifndef ADDPACKAGE_H
#define ADDPACKAGE_H

#include <QDialog>

class QShowEvent;

namespace Ui { class AddPackage; }

class AddPackage : public QDialog
{
    Q_OBJECT
public:
    explicit AddPackage(QWidget *parent = nullptr);
    ~AddPackage();
    bool setPackageIdForEdit(int id);

protected:
    void showEvent(QShowEvent *event) override;

private slots:
    void on_btnSave_clicked();
    void on_btnReset_clicked();

private:
    Ui::AddPackage *ui;
    int editingPackageId = -1;
};

#endif // ADDPACKAGE_H
