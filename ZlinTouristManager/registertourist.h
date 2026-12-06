#ifndef REGISTERTOURIST_H
#define REGISTERTOURIST_H

#include <QDialog>

class QShowEvent;
namespace Ui { class RegisterTourist; }

class RegisterTourist : public QDialog
{
    Q_OBJECT
public:
    explicit RegisterTourist(QWidget *parent = nullptr);
    ~RegisterTourist();
    bool setTouristIdForEdit(int id);

protected:
    void showEvent(QShowEvent *event) override;

private slots:
    void on_cmbChoosePackage_currentIndexChanged(int index);
    void on_btnRegister_clicked();
    void on_btnReset_clicked();

private:
    void loadPackages();
    bool loadTouristForEditing();

    Ui::RegisterTourist *ui;
    int editingTouristId = -1;
};

#endif // REGISTERTOURIST_H
