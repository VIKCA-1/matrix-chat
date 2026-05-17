#ifndef MAINWIDGET_H
#define MAINWIDGET_H

#include <QWidget>
#include <QPushButton>
#include <QLineEdit>
#include <QLabel>
#include "matrixclient.h"

class MatrixClient;
class chatwidget;

class MainWidget : public QWidget
{
    Q_OBJECT

public:
    MainWidget(QWidget *parent = nullptr);
    ~MainWidget();

private slots:
    void onRoomReady(const QString& roomId);
    void LoginCl();
    void LoginOk(const QString& token, const QString& uid);
    void LoginFl(const QString& err);

private:
    QLineEdit* serverIn;
    QLineEdit* loginIn;
    QLineEdit* passIn;
    QPushButton* loginBtn;
    QLabel* statusLabel;
    chatwidget *chatwin = nullptr;
    MatrixClient* cl;
};

#endif
