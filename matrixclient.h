#ifndef MATRIXCLIENT_H
#define MATRIXCLIENT_H
#include <QObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QUrl>
#include <QUrlQuery>
#include <QNetworkRequest>
#include <QDateTime>
#include <QTimer>

class MatrixClient : public QObject {
    Q_OBJECT
public:
    MatrixClient(QObject *parent = nullptr);
    ~MatrixClient();
    void createRoom(const QString& inviteeId);
    void getRooms();
    void login(const QString& server, const QString& name, const QString& pass);
    void sendM(const QString& roomId, const QString& msg);
    void sync();
    void getMessages(const QString& roomId, const QString& from = QString());
    QString Token() const { return token; }
    QString Userid() const { return userId; }
    QString Deviceid() const { return deviceId; }
    QString RoomId() const { return currentRoomId; }
signals:
    void roomReady(const QString& roomId);
    void loginOk(const QString& token, const QString& uid);
    void loginFl(const QString& err);
    void newM(const QString& sender, const QString& text);
private slots:
    void replydo(QNetworkReply* reply);
private:
    QString currentRoomId;
    QNetworkAccessManager* nam;
    QNetworkReply* currReply;
    QString action;
    QString serverUrl;
    QString token;
    QString userId;
    QString deviceId;
    QString nextBatch;
};

#endif
