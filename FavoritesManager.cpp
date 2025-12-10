#include "FavoritesManager.h"
#include <QDebug>

FavoritesManager::FavoritesManager(QObject *parent) : QObject(parent) {
  QString dataPath =
      QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
  QDir dir(dataPath);
  if (!dir.exists()) {
    dir.mkpath(".");
  }
  m_filePath = dataPath + "/favorites.json";
  load();
}

void FavoritesManager::addFavorite(const QString &name, const QString &tgid,
                                   const QString &mode) {
  Favorite fav;
  fav.name = name;
  fav.tgid = tgid;
  fav.mode = mode;
  m_favorites.append(fav);
  save();
  emit favoritesChanged();
}

void FavoritesManager::removeFavorite(int index) {
  if (index >= 0 && index < m_favorites.size()) {
    m_favorites.removeAt(index);
    save();
    emit favoritesChanged();
  }
}

QJsonArray FavoritesManager::getFavorites() const {
  QJsonArray array;
  for (const auto &fav : m_favorites) {
    QJsonObject obj;
    obj["name"] = fav.name;
    obj["tgid"] = fav.tgid;
    obj["mode"] = fav.mode;
    array.append(obj);
  }
  return array;
}

void FavoritesManager::load() {
  QFile file(m_filePath);
  if (!file.open(QIODevice::ReadOnly)) {
    qWarning() << "Could not open favorites file for reading:" << m_filePath;
    return;
  }

  QByteArray data = file.readAll();
  QJsonDocument doc = QJsonDocument::fromJson(data);
  QJsonArray array = doc.array();

  m_favorites.clear();
  for (const auto &val : array) {
    QJsonObject obj = val.toObject();
    Favorite fav;
    fav.name = obj["name"].toString();
    fav.tgid = obj["tgid"].toString();
    fav.mode = obj["mode"].toString();
    m_favorites.append(fav);
  }
  emit favoritesChanged();
}

void FavoritesManager::save() {
  QJsonArray array = getFavorites();
  QJsonDocument doc(array);
  QFile file(m_filePath);
  if (!file.open(QIODevice::WriteOnly)) {
    qWarning() << "Could not open favorites file for writing:" << m_filePath;
    return;
  }
  file.write(doc.toJson());
}
