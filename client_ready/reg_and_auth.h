#ifndef REG_AND_AUTH_H
#define REG_AND_AUTH_H

#include <QWidget>

namespace Ui {
class RegAndAuth;
}

class mainwindow;

class RegAndAuth : public QWidget
{
    Q_OBJECT

public:
    explicit RegAndAuth(QWidget *parent = nullptr);
    ~RegAndAuth() override;

    void setmainwindow(mainwindow *w);

private slots:
    void on_showRegisterButton_clicked();
    void on_showLoginButton_clicked();
    void on_regButton_clicked();
    void on_logButton_clicked();
    void on_statsButton_clicked();
    void onServerResponse(const QString &response);

private:
    Ui::RegAndAuth *ui;
    mainwindow *m_mainWindow;
};

#endif // REG_AND_AUTH_H
