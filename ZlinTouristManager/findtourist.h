#ifndef FINDTOURIST_H
#define FINDTOURIST_H

#include <QDialog>

class QAction;
class QStandardItemModel;
class QShowEvent;
namespace Ui { class FindTourist; }

class FindTourist : public QDialog
{
    Q_OBJECT
public:
    explicit FindTourist(QWidget *parent = nullptr);
    ~FindTourist();

public slots:
    void refreshTourists();

protected:
    void showEvent(QShowEvent *event) override;

private slots:
    void on_btnFind_clicked();

private:
    void loadTourists(const QString &filter = QString(), const QString &status = QString());
    int selectedTouristId() const;
    void registerTourist();
    void editTourist();
    void deleteTourist();
    void viewTouristDetails();
    void cancelBooking();

    Ui::FindTourist *ui;
    QStandardItemModel *model;
    QAction *refreshAction = nullptr;
    QAction *editAction = nullptr;
    QAction *deleteAction = nullptr;
    QAction *detailsAction = nullptr;
    QAction *registerAction = nullptr;
    QAction *cancelBookingAction = nullptr;
};

#endif // FINDTOURIST_H
