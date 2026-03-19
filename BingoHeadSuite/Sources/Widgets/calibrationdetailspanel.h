#pragma once
#include <QWidget>
#include <QVariantMap>

#include "Helpers/appsettings.h"
#include "Helpers/CalibrationTypes.h"
#include "Helpers/CalibrationIndex.h"
#include "Helpers/CalibrationStorage.h"

namespace Ui { class CalibrationDetailsPanel; }

class CalibrationDetailsPanel : public QWidget {
    Q_OBJECT
public:
    explicit CalibrationDetailsPanel(QWidget* parent=nullptr);
    ~CalibrationDetailsPanel();
    void setCalibrationData(const QString & paths);

private slots:
  void onSave();
  void onRevert();

private:
    Ui::CalibrationDetailsPanel* ui;
    CalibrationProfile m_lastLoaded;
    QString m_lastPaths;
};
