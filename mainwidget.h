#ifndef MAINWIDGET_H
#define MAINWIDGET_H
#include <QWidget>
#include <QPushButton>
#include <QLineEdit>
#include <QLabel>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QListWidget>

class MatrixClient;
class chatwidget;
class MainWidget : public QWidget {
    Q_OBJECT
public:
    MainWidget(QWidget *parent = nullptr);
    ~MainWidget();
private slots:
    void LoginCl();
    void LoginOk(const QString& token, const QString& uid);
    void LoginFl(const QString& err);
    void onRoomReady(const QString& roomId);
    void createNewRoom();
    void joinExistingRoom();
private:
    QLineEdit* serverIn;
    QLineEdit* loginIn;
    QLineEdit* passIn;
    QPushButton* loginBtn;
    QPushButton* createRoomBtn;
    QPushButton* joinRoomBtn;
    QLabel* statusLabel;
    chatwidget *chatwin = nullptr;
    MatrixClient* cl;
    QString currentUserId;
};

#endif
