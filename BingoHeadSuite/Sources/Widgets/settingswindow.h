#pragma once
#include <QWidget>
#include "Helpers/appsettings.h"
#include "Engines/audioengine.h"

class QComboBox;
namespace Ui { class SettingsWindow; }

class SettingsWindow : public QWidget {
    Q_OBJECT
public:
    explicit SettingsWindow(QWidget* parent = nullptr);
    ~SettingsWindow();

signals:
    void settingsApplied();
    void switchModeRequest();
/*
protected:
  void mousePressEvent(QMouseEvent *e) override;
  void mouseMoveEvent(QMouseEvent *e) override;
  void mouseReleaseEvent(QMouseEvent *e) override;
*/
private slots:
  void onApply();
  void onOk();
  void onCancel();

  void refreshApis();
  void refreshInputDevices();
  void refreshOutputDevices();

  void onApiChanged(int idx);
  void onInputChanged(int idx);
  void onOutputChanged(int idx);

  void browseRecordFolder();
  void browseCalibrationFolder();

public:
  void reloadSettings();

private:
  void loadFromSettings();
  void saveToSettings();

  void fillApis();
  void fillDevices();

  void updateDeviceInfo();
  int deviceIndexToCombo(int deviceId, bool input);
  int comboToDeviceId(QComboBox *combo) const;

private:
    Ui::SettingsWindow* ui;
    AppSettings m_settings;
    QVector<HostApiInfo> m_apis;
    QVector<DeviceInfo> m_devices;

    bool m_dragging = false;
    QPoint m_dragOffset;
};
