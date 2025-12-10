#include "TGIFHandler.h"

TGIFHandler::TGIFHandler(QObject *parent) : QObject(parent) {
  m_nam = new QNetworkAccessManager(this);
  connect(m_nam, &QNetworkAccessManager::finished, this,
          &TGIFHandler::onNetworkReply);
}

void TGIFHandler::searchTalkgroup(const QString &query) {
  // TGIF doesn't have a direct public search API documented well.
  // We might need to rely on a static list or a known endpoint.
  // For now, we'll simulate a search or try to hit a known endpoint if found.
  // Placeholder implementation:
  QJsonArray results;
  QJsonObject item;
  item["id"] = query;
  item["name"] = "TGIF Talkgroup " + query;
  results.append(item);
  emit talkgroupSearchResults(results);
}

void TGIFHandler::getLastHeard() {
  // Attempt to fetch Last Heard.
  // Since there's no official API, we might check
  // http://tgif.network:5040/api/sessions if accessible or just return empty
  // for now until we have a valid endpoint.

  QUrl url("http://tgif.network:5040/api/sessions"); // Speculative endpoint
                                                     // based on research
  QNetworkRequest request(url);
  m_nam->get(request);
}

void TGIFHandler::onNetworkReply(QNetworkReply *reply) {
  if (reply->error() == QNetworkReply::NoError) {
    QByteArray data = reply->readAll();
    QJsonDocument doc = QJsonDocument::fromJson(data);

    if (reply->url().toString().contains("sessions")) {
      if (doc.isArray()) {
        emit lastHeardResults(doc.array());
      } else if (doc.isObject()) {
        // Handle object response
        QJsonArray arr;
        arr.append(doc.object());
        emit lastHeardResults(arr);
      }
    }
  } else {
    emit errorOccurred(reply->errorString());
  }
  reply->deleteLater();
}
