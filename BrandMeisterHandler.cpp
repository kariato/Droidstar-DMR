#include "BrandMeisterHandler.h"
#include <QDebug>
#include <QUrlQuery>

BrandMeisterHandler::BrandMeisterHandler(QObject *parent) : QObject(parent) {
  m_manager = new QNetworkAccessManager(this);
}

void BrandMeisterHandler::setApiKey(const QString &key) { m_apiKey = key; }

void BrandMeisterHandler::searchTalkgroup(const QString &query) {
  // Note: BrandMeister API v2 might not have a direct "search" endpoint for
  // public use without auth. We'll assume a hypothetical endpoint or use the
  // 'talkgroup' endpoint if available. For now, let's try to query a specific
  // talkgroup info if query is numeric.

  QString urlStr = m_baseUrl + "talkgroup/" + query;
  QNetworkRequest request(QUrl(urlStr));
  // request.setRawHeader("Authorization", "Bearer " + m_apiKey.toUtf8()); // If
  // needed

  QNetworkReply *reply = m_manager->get(request);
  connect(reply, &QNetworkReply::finished, this, [this, reply]() {
    if (reply->error() == QNetworkReply::NoError) {
      QByteArray data = reply->readAll();
      QJsonDocument doc = QJsonDocument::fromJson(data);
      QJsonObject obj = doc.object();
      // Wrap in array for consistency
      QJsonArray results;
      results.append(obj);
      emit talkgroupSearchResults(results);
    } else {
      emit errorOccurred(reply->errorString());
    }
    reply->deleteLater();
  });
}

void BrandMeisterHandler::getStaticTalkgroups(const QString &deviceId) {
  if (m_apiKey.isEmpty()) {
    emit errorOccurred("API Key required");
    return;
  }

  QString urlStr = m_baseUrl + "device/" + deviceId + "/talkgroup";
  QNetworkRequest request(QUrl(urlStr));
  request.setRawHeader("Authorization", ("Bearer " + m_apiKey).toUtf8());

  QNetworkReply *reply = m_manager->get(request);
  connect(reply, &QNetworkReply::finished, this, [this, reply]() {
    if (reply->error() == QNetworkReply::NoError) {
      QByteArray data = reply->readAll();
      QJsonDocument doc = QJsonDocument::fromJson(data);
      QJsonArray array = doc.array(); // Or doc.object()["talkgroups"].toArray()
                                      // depending on API
      emit staticTalkgroupsReceived(array);
    } else {
      emit errorOccurred(reply->errorString());
    }
    reply->deleteLater();
  });
}

void BrandMeisterHandler::addStaticTalkgroup(const QString &deviceId, int slot,
                                             int talkgroup) {
  if (m_apiKey.isEmpty())
    return;

  QString urlStr = m_baseUrl + "device/" + deviceId + "/talkgroup";
  QNetworkRequest request(QUrl(urlStr));
  request.setRawHeader("Authorization", ("Bearer " + m_apiKey).toUtf8());
  request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

  QJsonObject json;
  json["slot"] = slot;
  json["group"] = talkgroup;

  m_manager->post(request, QJsonDocument(json).toJson());
}

void BrandMeisterHandler::removeStaticTalkgroup(const QString &deviceId,
                                                int slot, int talkgroup) {
  if (m_apiKey.isEmpty())
    return;

  QString urlStr = m_baseUrl + "device/" + deviceId + "/talkgroup/" +
                   QString::number(slot) + "/" + QString::number(talkgroup);
  QNetworkRequest request(QUrl(urlStr));
  request.setRawHeader("Authorization", ("Bearer " + m_apiKey).toUtf8());

  m_manager->deleteResource(request);
}

void BrandMeisterHandler::onReplyFinished(QNetworkReply *reply) {
  // Generic handler if needed
  reply->deleteLater();
}
