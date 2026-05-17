#include "matrixclient.h"
#include <QDebug>

MatrixClient::MatrixClient(QObject *parent) : QObject(parent)
{
    nam = new QNetworkAccessManager(this);
    currReply = nullptr;
    connect(nam, &QNetworkAccessManager::finished, this, &MatrixClient::replydo);
}

MatrixClient::~MatrixClient()
{
}

void MatrixClient::login(const QString& server, const QString& name, const QString& pass)
{
    action = "login";
    serverUrl = server;
    QUrl url(serverUrl + "/_matrix/client/v3/login");
    QNetworkRequest req(url);
    req.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    QJsonObject json;
    json["type"] = "m.login.password";
    json["user"] = name;
    json["password"] = pass;
    QByteArray data = QJsonDocument(json).toJson();
    currReply = nam->post(req, data);
}

void MatrixClient::sendM(const QString& roomId, const QString& msg)
{
    if (token.isEmpty()) {
        return;
    }
    action = "sendM";
    QString txnId = QString::number(QDateTime::currentSecsSinceEpoch());
    QUrl url = serverUrl + "/_matrix/client/v3/rooms/" + roomId + "/send/m.room.message/" + txnId;
    QNetworkRequest req(url);
    req.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    req.setRawHeader("Authorization", ("Bearer " + token).toUtf8());
    QJsonObject json;
    json["msgtype"] = "m.text";
    json["body"] = msg;
    QByteArray data = QJsonDocument(json).toJson();
    currReply = nam->post(req, data);
}

void MatrixClient::sync()
{
    if (token.isEmpty()) {
        return;
    }
    action = "sync";
    QUrl url(serverUrl + "/_matrix/client/v3/sync");
    QUrlQuery query;
    query.addQueryItem("timeout", "30000");
    if (!nextBatch.isEmpty()) {
        query.addQueryItem("since", nextBatch);
    }
    url.setQuery(query);
    QNetworkRequest req(url);
    req.setRawHeader("Authorization", ("Bearer " + token).toUtf8());
    currReply = nam->get(req);
}

void MatrixClient::getMessages(const QString& roomId, const QString& from)
{
    action = "getMessages";
    QUrl url(serverUrl + "/_matrix/client/v3/rooms/" + roomId + "/messages");
    QUrlQuery query;
    query.addQueryItem("dir", "b");
    if (!from.isEmpty()) {
        query.addQueryItem("from", from);
    }
    url.setQuery(query);
    QNetworkRequest req(url);
    req.setRawHeader("Authorization", ("Bearer " + token).toUtf8());
    currReply = nam->get(req);
}

void MatrixClient::replydo(QNetworkReply* reply)
{
    if (reply != currReply) {
        reply->deleteLater();
        return;
    }
    QByteArray data = reply->readAll();
    QJsonDocument doc = QJsonDocument::fromJson(data);
    QJsonObject json = doc.object();
    if (action == "login") {
        token = json["access_token"].toString();
        userId = json["user_id"].toString();
        deviceId = json["device_id"].toString();
        emit loginOk(token, userId);
    }
    else if (action == "createRoom") {
        currentRoomId = json["room_id"].toString();
        qDebug() << "Комната создана! ID:" << currentRoomId;
        emit roomReady(currentRoomId);
    }
    else if (action == "getRooms") {
        QJsonArray rooms = json["joined_rooms"].toArray();
        if (rooms.size() > 0) {
            currentRoomId = rooms[0].toString();
            emit roomReady(currentRoomId);
        }
    }
    else if (action == "sync") {
        nextBatch = json["next_batch"].toString();
        QJsonObject rooms = json["rooms"].toObject();
        QJsonObject joined = rooms["join"].toObject();
        for (const QString& roomId : joined.keys()) {
            QJsonObject room = joined[roomId].toObject();
            QJsonObject timeline = room["timeline"].toObject();
            QJsonArray events = timeline["events"].toArray();
            for (const QJsonValue& event : events) {
                QJsonObject eventObj = event.toObject();
                if (eventObj["type"].toString() == "m.room.message") {
                    QString sender = eventObj["sender"].toString();
                    QJsonObject content = eventObj["content"].toObject();
                    QString body = content["body"].toString();
                    if (sender != userId) {
                        emit newM(sender, body);
                    }
                }
            }
        }
        QTimer::singleShot(1000, this, &MatrixClient::sync);
    }
    else if (action == "getMessages") {
        QJsonArray chunk = json["chunk"].toArray();
        for (int i = chunk.size() - 1; i >= 0; i--) {
            QJsonObject event = chunk[i].toObject();
            if (event["type"].toString() == "m.room.message") {
                QString sender = event["sender"].toString();
                QJsonObject content = event["content"].toObject();
                QString body = content["body"].toString();
                if (sender != userId) {
                    emit newM(sender, body);
                }
            }
        }
    }
    currReply = nullptr;
    reply->deleteLater();
}

void MatrixClient::createRoom(const QString& inviteeId)
{
    action = "createRoom";
    QUrl url(serverUrl + "/_matrix/client/v3/createRoom");
    QNetworkRequest req(url);
    req.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    req.setRawHeader("Authorization", ("Bearer " + token).toUtf8());
    QJsonObject json;
    QJsonArray inviteList;
    inviteList.append(inviteeId);
    json["invite"] = inviteList;
    json["is_direct"] = true;
    json["preset"] = "trusted_private_chat";
    QByteArray data = QJsonDocument(json).toJson();
    currReply = nam->post(req, data);
}

void MatrixClient::getRooms()
{
    action = "getRooms";
    QUrl url(serverUrl + "/_matrix/client/v3/joined_rooms");
    QNetworkRequest req(url);
    req.setRawHeader("Authorization", ("Bearer " + token).toUtf8());
    currReply = nam->get(req);
}
