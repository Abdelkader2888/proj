#include "reg_and_auth.h"
#include "mainwindow.h"
#include "ui_reg_and_auth.h"
#include "client.h"

RegAndAuth::RegAndAuth(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::RegAndAuth),
    m_mainWindow(nullptr)
{
    ui->setupUi(this);

    ui->groupRegister->setVisible(false);
    ui->groupLogin->setVisible(true);
    ui->showLoginButton->setVisible(false);

    connect(Client::getInstance(), &Client::msgFromServer,
            this, &RegAndAuth::onServerResponse);
}

RegAndAuth::~RegAndAuth()
{
    delete ui;
}

void RegAndAuth::setmainwindow(mainwindow *w)
{
    m_mainWindow = w;
}

void RegAndAuth::on_showRegisterButton_clicked()
{
    ui->groupLogin->setVisible(false);
    ui->groupRegister->setVisible(true);
    ui->showRegisterButton->setVisible(false);
    ui->showLoginButton->setVisible(true);
    ui->regResultLabel->clear();
    ui->logResultLabel->clear();
    ui->statsResultLabel->clear();
}

void RegAndAuth::on_showLoginButton_clicked()
{
    ui->groupRegister->setVisible(false);
    ui->groupLogin->setVisible(true);
    ui->showLoginButton->setVisible(false);
    ui->showRegisterButton->setVisible(true);
    ui->regResultLabel->clear();
    ui->logResultLabel->clear();
    ui->statsResultLabel->clear();
}

void RegAndAuth::on_regButton_clicked()
{
    QString login = ui->regLoginEdit->text().trimmed();
    QString pass  = ui->regPassEdit->text().trimmed();
    if (login.isEmpty() || pass.isEmpty()) {
        ui->regResultLabel->setText("Заполните login и password");
        return;
    }
    QString cmd = QString("reg&%1,%2").arg(login, pass);
    Client::getInstance()->sendMsgToServer(cmd);
    ui->regResultLabel->setText("Ожидаем ответ...");
}

void RegAndAuth::on_logButton_clicked()
{
    QString login = ui->logLoginEdit->text().trimmed();
    QString pass  = ui->logPassEdit->text().trimmed();
    if (login.isEmpty() || pass.isEmpty()) {
        ui->logResultLabel->setText("Заполните login и password");
        return;
    }
    Client::getInstance()->setCurrentUser(login);
    QString cmd = QString("auth&%1,%2").arg(login, pass);
    Client::getInstance()->sendMsgToServer(cmd);
    ui->logResultLabel->setText("Ожидаем ответ...");
}

void RegAndAuth::on_statsButton_clicked()
{
    Client::getInstance()->sendMsgToServer("stats");
    ui->statsResultLabel->setText("Ожидаем ответ...");
}

void RegAndAuth::onServerResponse(const QString &response)
{
    if (response.startsWith("REGISTER_OK") || response.startsWith("REGISTER_ERR")) {
        ui->regResultLabel->setText(response);
    }
    else if (response.startsWith("AUTH_OK")) {
        ui->logResultLabel->setText(response);
        hide();

        QString role = "user";
        int roleIdx = response.indexOf("role=");
        if (roleIdx >= 0)
            role = response.mid(roleIdx + 5).trimmed();

        if (!m_mainWindow)
            m_mainWindow = new mainwindow;
        m_mainWindow->setUserRole(role);
        m_mainWindow->show();
    }
    else if (response.startsWith("AUTH_ERR")) {
        ui->logResultLabel->setText(response);
    }
    else if (response.startsWith("STATS")) {
        ui->statsResultLabel->setText(response);
    }
}
