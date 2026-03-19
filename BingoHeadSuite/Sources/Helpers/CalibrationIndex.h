#pragma once
#include <QObject>
#include <QVector>
#include <QString>
#include <QFileSystemWatcher>
#include <QDateTime>

struct CalibrationSummary {
    QString path;
    QString name;
    QString timestamp;  // yyyyMMdd_HHmmss
    QString dutMode;    // "Same"/"Different"
    QString refChannel; // "Left"/"Right"
    int     sampleRate = 0;
    bool    isChecked=false;
};

class CalibrationIndex : public QObject
{
    Q_OBJECT
public:
    explicit CalibrationIndex(QObject* parent=nullptr);

    void setFolder(const QString& folder);
    const QString& folder() const { return m_folder; }

    void rescan();

    const QVector<CalibrationSummary>& items() const { return m_items; }
    CalibrationSummary & item(int i) { return m_items[i]; }

signals:
    void changed();

private:
    bool readSummary(const QString& filePath, CalibrationSummary& out);

    QString m_folder;
    QVector<CalibrationSummary> m_items;
    QFileSystemWatcher m_watcher;
};
