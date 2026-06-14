#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QWidget>

namespace Ui {
class mainwindow;
}

class mainwindow : public QWidget
{
    Q_OBJECT

public:
    explicit mainwindow(QWidget *parent = nullptr);
    ~mainwindow() override;
    void setUserRole(const QString &role);

private slots:
    void on_rsaButton_clicked();
    void on_shaButton_clicked();
    void on_divButton_clicked();
    void on_graphButton_clicked();
    void on_mystatsButton_clicked();
    void on_adminButton_clicked();
    void on_backButton_clicked();
    void onServerResponse(const QString &response);

private:
    void updateRoleVisibility();
    void fillStatsTable(const QString &response);

    Ui::mainwindow *ui;
    QString m_role;
};

#endif // MAINWINDOW_H
