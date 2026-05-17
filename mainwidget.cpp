#include "mainwidget.h"
#include "chatwidget.h"
#include "matrixclient.h"
#include <QVBoxLayout>
#include <QGridLayout>
#include <QMessageBox>
#include <QDebug>
#include <QInputDialog>

MainWidget::MainWidget(QWidget *parent) : QWidget(parent)
{
    setWindowTitle("Matrix Client");
    resize(400, 250);

    cl = new MatrixClient(this);
    QGridLayout* grid = new QGridLayout(this);
    QLabel* serverLbl = new QLabel("Сервер:", this);
    serverIn = new QLineEdit(this);
    QLabel* loginLbl = new QLabel("Логин:", this);
    loginIn = new QLineEdit(this);
    QLabel* passLbl = new QLabel("Пароль:", this);
    passIn = new QLineEdit(this);
    loginBtn = new QPushButton("Войти", this);
    createRoomBtn = new QPushButton("Создать комнату", this);
    joinRoomBtn = new QPushButton("Подключиться к комнате", this);
    statusLabel = new QLabel("Готово", this);

    serverIn->setPlaceholderText("https://matrix.org");
    grid->addWidget(serverLbl, 0, 0);
    grid->addWidget(serverIn, 0, 1);
    loginIn->setPlaceholderText("@username:matrix.org");
    grid->addWidget(loginLbl, 1, 0);
    grid->addWidget(loginIn, 1, 1);
    passIn->setEchoMode(QLineEdit::Password);
    passIn->setPlaceholderText("password");
    grid->addWidget(passLbl, 2, 0);
    grid->addWidget(passIn, 2, 1);
    grid->addWidget(loginBtn, 3, 0, 1, 2);
    createRoomBtn->setVisible(false);
    grid->addWidget(createRoomBtn, 4, 0);
    joinRoomBtn->setVisible(false);
    grid->addWidget(joinRoomBtn, 4, 1);
    statusLabel->setStyleSheet("color: gray;");
    grid->addWidget(statusLabel, 5, 0, 1, 2);

    connect(cl, &MatrixClient::loginOk, this, &MainWidget::LoginOk);
    connect(cl, &MatrixClient::loginFl, this, &MainWidget::LoginFl);
    connect(cl, &MatrixClient::roomReady, this, &MainWidget::onRoomReady);
    connect(loginBtn, &QPushButton::clicked, this, &MainWidget::LoginCl);
    connect(createRoomBtn, &QPushButton::clicked, this, &MainWidget::createNewRoom);
    connect(joinRoomBtn, &QPushButton::clicked, this, &MainWidget::joinExistingRoom);
}

MainWidget::~MainWidget()
{
    if (chatwin) {
        delete chatwin;
        chatwin = nullptr;
    }
}

void MainWidget::LoginCl()
{
    QString server = serverIn->text().trimmed();
    QString login = loginIn->text().trimmed();
    QString pass = passIn->text();

    if (server.isEmpty() || login.isEmpty() || pass.isEmpty()){
        statusLabel->setText("Заполните все поля");
        return;
    }
    loginBtn->setEnabled(false);
    statusLabel->setText("Выполняется вход...");
    statusLabel->setStyleSheet("color: blue;");
    cl->login(server, login, pass);
}

void MainWidget::LoginOk(const QString& token, const QString& uid)
{
    currentUserId = uid;
    statusLabel->setText(QString("Вы вошли как %1").arg(uid));
    statusLabel->setStyleSheet("color: green;");
    loginBtn->setVisible(false);
    createRoomBtn->setVisible(true);
    joinRoomBtn->setVisible(true);
}

void MainWidget::LoginFl(const QString& err)
{
    loginBtn->setEnabled(true);
    statusLabel->setText("Ошибка: " + err);
    statusLabel->setStyleSheet("color: red;");
    QMessageBox::warning(this, "Ошибка входа", err);
}

void MainWidget::createNewRoom()
{
    QString friendId = QInputDialog::getText(this, "Создание комнаты",
                                             "Введите ID собеседника (@user:matrix.org):\n");
    statusLabel->setText("Создание комнаты");
    cl->createRoom(friendId);
}

void MainWidget::joinExistingRoom()
{
    QString roomId = QInputDialog::getText(this, "Подключение к комнате",
                                           "Введите ID комнаты:");
    if (!roomId.isEmpty()) {
        onRoomReady(roomId);
    }
}

void MainWidget::onRoomReady(const QString& roomId)
{
    QMessageBox::information(this, "Комната",
                             QString("ID комнаты: %1\n\nЭтот ID собеседнику для подключения.").arg(roomId));
    if (!chatwin) {
        chatwin = new chatwidget(cl, roomId);
    }
    this->hide();
    chatwin->show();
}
