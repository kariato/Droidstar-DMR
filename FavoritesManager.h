#ifndef FAVORITESMANAGER_H
#define FAVORITESMANAGER_H

#include <QDir>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QList>
#include <QObject>
#include <QStandardPaths>

struct Favorite {
  QString name;
  QString tgid;
  QString mode;
};

class FavoritesManager : public QObject {
  Q_OBJECT
public:
  explicit FavoritesManager(QObject *parent = nullptr);

  Q_INVOKABLE void addFavorite(const QString &name, const QString &tgid,
                               const QString &mode);
  Q_INVOKABLE void removeFavorite(int index);
  Q_INVOKABLE QJsonArray getFavorites() const;
  Q_INVOKABLE void load();
  Q_INVOKABLE void save();

signals:
  void favoritesChanged();

private:
  QList<Favorite> m_favorites;
  QString m_filePath;
};

#endif // FAVORITESMANAGER_H
