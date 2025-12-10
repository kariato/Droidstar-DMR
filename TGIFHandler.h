#ifndef TGIFHANDLER_H
#define TGIFHANDLER_H

#include <QDebug>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QObject>

class TGIFHandler : public QObject {
  Q_OBJECT
public:
  explicit TGIFHandler(QObject *parent = nullptr);

  Q_INVOKABLE void searchTalkgroup(const QString &query);
  Q_INVOKABLE void getLastHeard();

signals:
  void talkgroupSearchResults(const QJsonArray &results);
  void lastHeardResults(const QJsonArray &results);
  void errorOccurred(const QString &error);

private slots:
  void onNetworkReply(QNetworkReply *reply);

private:
  QNetworkAccessManager *m_nam;
};

#endif // TGIFHANDLER_H
