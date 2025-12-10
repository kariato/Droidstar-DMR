#include "ConfigManager.h"

ConfigManager::ConfigManager(QObject *parent) : QObject(parent) {
  QString dataLocation =
      QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
  QDir dir(dataLocation);
  if (!dir.exists()) {
    dir.mkpath(".");
  }
  m_filePath = dataLocation + "/profiles.json";
  load();
}

void ConfigManager::addConfig(const QString &name, const QVariantMap &data) {
  DMRConfig config = DMRConfig::fromMap(data);
  config.name = name; // Ensure name is set

  // Check if exists and update, or append
  bool found = false;
  for (int i = 0; i < m_configs.size(); ++i) {
    if (m_configs[i].name == name) {
      m_configs[i] = config;
      found = true;
      break;
    }
  }

  if (!found) {
    m_configs.append(config);
  }

  save();
  emit configsUpdated();
}

void ConfigManager::updateConfig(const QString &name, const QVariantMap &data) {
  addConfig(name, data); // Reuse add logic which handles update
}

void ConfigManager::removeConfig(const QString &name) {
  for (int i = 0; i < m_configs.size(); ++i) {
    if (m_configs[i].name == name) {
      m_configs.removeAt(i);
      save();
      emit configsUpdated();
      return;
    }
  }
}

QVariantList ConfigManager::getConfigs() const {
  QVariantList list;
  for (const auto &config : m_configs) {
    list.append(config.toMap());
  }
  return list;
}

QVariantMap ConfigManager::getConfig(const QString &name) const {
  for (const auto &config : m_configs) {
    if (config.name == name) {
      return config.toMap();
    }
  }
  return QVariantMap();
}

void ConfigManager::load() {
  QFile file(m_filePath);
  if (!file.open(QIODevice::ReadOnly)) {
    qDebug() << "Could not open profiles file for reading:" << m_filePath;
    return;
  }

  QByteArray data = file.readAll();
  QJsonDocument doc = QJsonDocument::fromJson(data);
  QJsonArray array = doc.array();

  m_configs.clear();
  for (const auto &val : array) {
    m_configs.append(DMRConfig::fromMap(val.toObject().toVariantMap()));
  }
  file.close();
  emit configsUpdated();
}

void ConfigManager::save() {
  QJsonArray array;
  for (const auto &config : m_configs) {
    array.append(QJsonObject::fromVariantMap(config.toMap()));
  }

  QJsonDocument doc(array);
  QFile file(m_filePath);
  if (!file.open(QIODevice::WriteOnly)) {
    qDebug() << "Could not open profiles file for writing:" << m_filePath;
    return;
  }

  file.write(doc.toJson());
  file.close();
}
