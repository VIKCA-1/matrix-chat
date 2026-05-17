#include "chatwidget.h"
#include "matrixclient.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QScrollBar>
#include <QSqlError>
#include <QDebug>
#include <QDir>
#include <QMessageBox>

chatwidget::chatwidget(MatrixClient* client, const QString& roomId, QWidget *parent) : QWidget(parent), matrixClient(client), roomId(roomId) {
    setWindowTitle("Чат");
    resize(600, 400);
    initdb();

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    QHBoxLayout *topLayout = new QHBoxLayout();
    QLabel *roomLabel = new QLabel(QString("Комната: %1").arg(roomId), this);
    QPushButton *copyBtn = new QPushButton("Копировать ID", this);
    input = new QLineEdit(this);
    sendB = new QPushButton("Отправить", this);
    mainLayout->addLayout(topLayout);
    chat = new QTextEdit(this);
    QHBoxLayout *inputLayout = new QHBoxLayout();

    roomLabel->setStyleSheet("color: gray; font-size: 9px;");
    topLayout->addWidget(roomLabel);
    copyBtn->setFixedSize(120, 25);
    topLayout->addWidget(copyBtn);
    mainLayout->addLayout(topLayout);
    chat->setReadOnly(true);
    mainLayout->addWidget(chat);
    sendB->setFixedSize(100, 40);
    inputLayout->addWidget(input);
    inputLayout->addWidget(sendB);
    mainLayout->addLayout(inputLayout);
    matrixClient->getMessages(roomId);
    matrixClient->sync();
    loadM();

    connect(copyBtn, &QPushButton::clicked, this, &chatwidget::copyRoomId);
    connect(sendB, &QPushButton::clicked, this, &chatwidget::sendM);
    connect(input, &QLineEdit::returnPressed, this, &chatwidget::sendM);
    connect(matrixClient, &MatrixClient::newM, this, &chatwidget::addMessage);
}

chatwidget::~chatwidget()
{
    if (db.isOpen()) {
        db.close();
    }
}

void chatwidget::copyRoomId()
{
    QApplication::clipboard()->setText(roomId);
}

void chatwidget::initdb() {
    db = QSqlDatabase::addDatabase("QSQLITE", "chat_" + roomId);
    QString dbPath = QDir::currentPath() + "/chat_" + roomId.mid(1, 10) + ".db";
    db.setDatabaseName(dbPath);
    if (!db.open()) {
        qDebug() << "Ошибка открытия дб:" << db.lastError().text();
        return;
    }
    QSqlQuery query(db);
    query.exec(
        "CREATE TABLE IF NOT EXISTS messages ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "sender TEXT NOT NULL,"
        "message TEXT NOT NULL,"
        "timestamp DATETIME DEFAULT CURRENT_TIMESTAMP"
        ")"
        );
}

void chatwidget::loadM() {
    QSqlQuery query(db);
    query.exec("SELECT sender, message FROM messages ORDER BY id ASC");
    while (query.next()) {
        QString sender = query.value(0).toString();
        QString msg = query.value(1).toString();
        QString displayMsg;
        if (sender == matrixClient->Userid()) {
            displayMsg = QString("Я: %1").arg(msg);
        } else {
            displayMsg = QString("%1: %2").arg(sender, msg);
        }
        chat->append(displayMsg);
    }
}

void chatwidget::saveM(const QString& sender, const QString& msg) {
    QSqlQuery query(db);
    query.prepare("INSERT INTO messages (sender, message) VALUES (:sender, :msg)");
    query.bindValue(":sender", sender);
    query.bindValue(":msg", msg);
    if (!query.exec()) {
        qDebug() << "Ошибка сохранения сообщения:" << query.lastError().text();
    }
}

void chatwidget::addMessage(const QString& sender, const QString& msg) {
    QString displayMsg;
    if (sender == matrixClient->Userid()) {
        displayMsg = QString("Я: %1").arg(msg);
    } else {
        displayMsg = QString("%1: %2").arg(sender, msg);
    }
    saveM(sender, msg);
    chat->append(displayMsg);
}

void chatwidget::sendM() {
    QString msg = input->text().trimmed();
    if (!msg.isEmpty()) {
        matrixClient->sendM(roomId, msg);
        addMessage(matrixClient->Userid(), msg);
        input->clear();
    }
}
