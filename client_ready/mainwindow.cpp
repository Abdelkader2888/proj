#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "client.h"
#include "reg_and_auth.h"
#include <QApplication>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QHeaderView>

mainwindow::mainwindow(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::mainwindow)
{
    ui->setupUi(this);

    connect(ui->backButton, &QPushButton::clicked, this, &mainwindow::on_backButton_clicked);
    connect(Client::getInstance(), &Client::msgFromServer,
            this, &mainwindow::onServerResponse);

    updateRoleVisibility();
}

mainwindow::~mainwindow()
{
    delete ui;
}

void mainwindow::setUserRole(const QString &role)
{
    m_role = role.trimmed().toLower();
    updateRoleVisibility();
}

void mainwindow::updateRoleVisibility()
{
    bool isAdmin = (m_role == "admin");
    ui->adminGroup->setVisible(isAdmin);
    ui->mystatsButton->setVisible(!isAdmin);
}

void mainwindow::on_backButton_clicked()
{
    hide();
    foreach (QWidget *w, QApplication::topLevelWidgets()) {
        RegAndAuth *ra = qobject_cast<RegAndAuth*>(w);
        if (ra) {
            ra->show();
            break;
        }
    }
}

void mainwindow::on_rsaButton_clicked()
{
    QString text = ui->rsaInputEdit->text().trimmed();
    if (text.isEmpty()) {
        ui->rsaResultLabel->setText("Enter text");
        return;
    }
    Client::getInstance()->sendMsgToServer(QString("rsa&%1").arg(text));
    ui->rsaResultLabel->setText("Waiting...");
}

void mainwindow::on_shaButton_clicked()
{
    QString text = ui->shaInputEdit->text().trimmed();
    if (text.isEmpty()) {
        ui->shaResultLabel->setText("Enter text");
        return;
    }
    Client::getInstance()->sendMsgToServer(QString("sha512&%1").arg(text));
    ui->shaResultLabel->setText("Waiting...");
}

void mainwindow::on_divButton_clicked()
{
    QString a = ui->divAEdit->text().trimmed();
    QString b = ui->divBEdit->text().trimmed();
    QString eps = ui->divEpsEdit->text().trimmed();
    QString target = ui->divTargetEdit->text().trimmed();
    if (a.isEmpty() || b.isEmpty() || eps.isEmpty()) {
        ui->divResultLabel->setText("Enter a, b, epsilon");
        return;
    }
    if (target.isEmpty()) target = "2";
    QString cmd = QString("division&%1,%2,%3,%4").arg(a, b, eps, target);
    Client::getInstance()->sendMsgToServer(cmd);
    ui->divResultLabel->setText("Waiting...");
}

void mainwindow::on_graphButton_clicked()
{
    QString s = ui->graphSEdit->text().trimmed();
    QString t = ui->graphTEdit->text().trimmed();
    if (s.isEmpty() || t.isEmpty()) {
        ui->graphResultLabel->setText("Enter source & target");
        return;
    }
    Client::getInstance()->sendMsgToServer(QString("graph&%1,%2").arg(s, t));
    ui->graphResultLabel->setText("Waiting...");
}

void mainwindow::on_mystatsButton_clicked()
{
    QString login = Client::getInstance()->currentUser();
    Client::getInstance()->sendMsgToServer(QString("mystats&%1").arg(login));
    ui->statsTable->setRowCount(0);
}

void mainwindow::on_adminButton_clicked()
{
    QString adminLogin = Client::getInstance()->currentUser();
    QString target = ui->adminTargetEdit->text().trimmed();
    QString newRole = ui->adminRoleEdit->text().trimmed();
    QString pass = ui->adminPassEdit->text().trimmed();
    if (target.isEmpty() || newRole.isEmpty() || pass.isEmpty()) {
        ui->adminResultLabel->setText("Fill all admin fields");
        return;
    }
    QString cmd = QString("admin&%1,%2,%3,%4").arg(adminLogin, pass, target, newRole);
    Client::getInstance()->sendMsgToServer(cmd);
    ui->adminResultLabel->setText("Waiting...");
}

void mainwindow::fillStatsTable(const QString &response)
{
    QStringList lines = response.split("\r\n", Qt::SkipEmptyParts);
    if (lines.isEmpty()) return;

    QString headerLine;
    int dataStart = 0;
    for (int i = 0; i < lines.size(); ++i) {
        if (lines[i].contains('\t')) {
            headerLine = lines[i];
            dataStart = i + 1;
            break;
        }
    }
    if (headerLine.isEmpty()) return;

    QStringList headers = headerLine.split('\t');
    ui->statsTable->setColumnCount(headers.size());
    ui->statsTable->setHorizontalHeaderLabels(headers);
    ui->statsTable->setRowCount(lines.size() - dataStart);

    for (int r = 0; r < lines.size() - dataStart; ++r) {
        QStringList cols = lines[dataStart + r].split('\t');
        for (int c = 0; c < cols.size() && c < headers.size(); ++c)
            ui->statsTable->setItem(r, c, new QTableWidgetItem(cols[c]));
    }
    ui->statsTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}

void mainwindow::onServerResponse(const QString &response)
{
    if (response.startsWith("RSA")) {
        ui->rsaResultLabel->setText(response);
    }
    else if (response.startsWith("SHA512")) {
        ui->shaResultLabel->setText(response);
    }
    else if (response.startsWith("DIV_")) {
        ui->divResultLabel->setText(response);
    }
    else if (response.startsWith("GRAPH")) {
        ui->graphResultLabel->setText(response);
    }
    else if (response.startsWith("MYSTATS")) {
        fillStatsTable(response);
    }
    else if (response.startsWith("STATS")) {
        fillStatsTable(response);
    }
    else if (response.startsWith("ADMIN_")) {
        ui->adminResultLabel->setText(response);
    }
    else {
        ui->outputLabel->setText(response);
    }
}
