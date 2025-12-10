#ifndef CONFIGMANAGER_H
#define CONFIGMANAGER_H

#include <QDebug>
#include <QDir>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QList>
#include <QObject>
#include <QStandardPaths>
#include <QString>
#include <QVariant>

struct DMRConfig {
  QString name;
  QString callsign;
  QString dmrId;
  QString host;
  QString password;
  QString essid;
  QString options;
  QString description;
  QString location;
  QString url;
  QString latitude;
  QString longitude;

  QVariantMap toMap() const {
    QVariantMap map;
    map["name"] = name;
    map["callsign"] = callsign;
    map["dmrId"] = dmrId;
    map["host"] = host;
    map["password"] = password;
    map["essid"] = essid;
    map["options"] = options;
    map["description"] = description;
    map["location"] = location;
    map["url"] = url;
    map["latitude"] = latitude;
    map["longitude"] = longitude;
    return map;
  }

  static DMRConfig fromMap(const QVariantMap &map) {
    DMRConfig config;
    config.name = map["name"].toString();
    config.callsign = map["callsign"].toString();
    config.dmrId = map["dmrId"].toString();
    config.host = map["host"].toString();
    config.password = map["password"].toString();
    config.essid = map["essid"].toString();
    config.options = map["options"].toString();
    config.description = map["description"].toString();
    config.location = map["location"].toString();
    config.url = map["url"].toString();
    config.latitude = map["latitude"].toString();
    config.longitude = map["longitude"].toString();
    return config;
  }
};

class ConfigManager : public QObject {
  Q_OBJECT
public:
  explicit ConfigManager(QObject *parent = nullptr);

  Q_INVOKABLE void addConfig(const QString &name, const QVariantMap &data);
  Q_INVOKABLE void updateConfig(const QString &name, const QVariantMap &data);
  Q_INVOKABLE void removeConfig(const QString &name);
  Q_INVOKABLE QVariantList getConfigs() const;
  Q_INVOKABLE QVariantMap getConfig(const QString &name) const;
  Q_INVOKABLE void load();
  Q_INVOKABLE void save();

signals:
  void configsUpdated();

private:
  QList<DMRConfig> m_configs;
  QString m_filePath;
};

#endif // CONFIGMANAGER_H
