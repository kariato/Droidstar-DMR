#ifndef BRANDMEISTERHANDLER_H
#define BRANDMEISTERHANDLER_H

#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QObject>

class BrandMeisterHandler : public QObject {
  Q_OBJECT
public:
  explicit BrandMeisterHandler(QObject *parent = nullptr);

  Q_INVOKABLE void searchTalkgroup(const QString &query);
  Q_INVOKABLE void getStaticTalkgroups(const QString &deviceId);
  Q_INVOKABLE void addStaticTalkgroup(const QString &deviceId, int slot,
                                      int talkgroup);
  Q_INVOKABLE void removeStaticTalkgroup(const QString &deviceId, int slot,
                                         int talkgroup);
  Q_INVOKABLE void setApiKey(const QString &key);

signals:
  void talkgroupSearchResults(QJsonArray results);
  void staticTalkgroupsReceived(QJsonArray talkgroups);
  void errorOccurred(QString error);

private slots:
  void onReplyFinished(QNetworkReply *reply);

private:
  QNetworkAccessManager *m_manager;
  QString m_apiKey;
  QString m_baseUrl = "https://api.brandmeister.network/v2/";
};

#endif // BRANDMEISTERHANDLER_H
