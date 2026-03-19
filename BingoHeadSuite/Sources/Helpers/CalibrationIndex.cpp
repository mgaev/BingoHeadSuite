#include "CalibrationIndex.h"
#include <QDir>
#include <QFileInfoList>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>

CalibrationIndex::CalibrationIndex(QObject* parent) : QObject(parent)
{
    connect(&m_watcher, &QFileSystemWatcher::directoryChanged, this, [this](const QString&){
        rescan();
    });
}

void CalibrationIndex::setFolder(const QString& folder)
{
    if (folder == m_folder) return;
    if (!m_folder.isEmpty())
        m_watcher.removePath(m_folder);

    m_folder = folder;
    if (!m_folder.isEmpty())
        m_watcher.addPath(m_folder);

    rescan();
}

static bool isCalibrationJson(const QString& fileName)
{
    return fileName.endsWith(".json", Qt::CaseInsensitive);
}

void CalibrationIndex::rescan()
{
    QVector<CalibrationSummary> list;
    if (!m_folder.isEmpty()) {
        QDir d(m_folder);
        auto files = d.entryInfoList(QStringList() << "*.json", QDir::Files | QDir::Readable, QDir::Time | QDir::Reversed);
        for (const QFileInfo& fi : files) {
            if (!isCalibrationJson(fi.fileName())) continue;
            CalibrationSummary s;
            if (readSummary(fi.absoluteFilePath(), s))
                list.push_back(std::move(s));
        }
    }
    m_items.swap(list);
    emit changed();
}

bool CalibrationIndex::readSummary(const QString& filePath, CalibrationSummary& out)
{
    QFile f(filePath);
    if (!f.open(QIODevice::ReadOnly)) return false;
    QByteArray data = f.read(64*1024);
    f.close();

    QJsonParseError pe{};
    QJsonDocument doc = QJsonDocument::fromJson(data, &pe);
    if (pe.error != QJsonParseError::NoError || !doc.isObject()) {
        if (!f.open(QIODevice::ReadOnly)) return false;
        data = f.readAll();
        f.close();
        doc = QJsonDocument::fromJson(data, &pe);
        if (pe.error != QJsonParseError::NoError || !doc.isObject())
            return false;
    }
    QJsonObject o = doc.object();
    if (o["version"].toInt() != 1) return false;

    out.path       = filePath;
    out.name       = o["name"].toString();
    out.timestamp  = o["timestamp"].toString();
    out.sampleRate = o["sampleRate"].toInt();

    out.refChannel = o["refChannel"].toString();
    out.dutMode    = o["dutMode"].toString();

    if (out.name.trimmed().isEmpty())
        out.name = QFileInfo(filePath).baseName();

    return true;
}
