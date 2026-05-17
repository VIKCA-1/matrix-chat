#ifndef CHATWIDGET_H
#define CHATWIDGET_H
#include <QWidget>
#include <QTextEdit>
#include <QLineEdit>
#include <QPushButton>
#include <QGridLayout>
#include <QLabel>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QClipboard>
#include <QApplication>

class MatrixClient;
class chatwidget : public QWidget {
    Q_OBJECT
public:
    chatwidget(MatrixClient* client, const QString& roomId, QWidget *parent = nullptr);
    ~chatwidget();
    void addMessage(const QString& sender, const QString& msg);
private slots:
    void sendM();
    void copyRoomId();
private:
    void initdb();
    void loadM();
    void saveM(const QString& sender, const QString& msg);
    QTextEdit *chat;
    QLineEdit *input;
    QPushButton *sendB;
    QSqlDatabase db;
    MatrixClient* matrixClient;
    QString roomId;
};

#endif
