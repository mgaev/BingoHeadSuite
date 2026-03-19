#pragma once
#include <QDialog>

namespace Ui { class PlotSettingsDialog; }

struct PlotSettings {
    bool autoX = true;
    double minXauto = 0.0, maxXauto = 1.0;
    double minXcurrent = 0.0, maxXcurrent = 1.0;

    bool autoY = true;
    double minYauto = 0.0, maxYauto = 1.0;
    double minYcurrent = 0.0, maxYcurrent = 1.0;

    bool showVerticalGrid_ = true;
    bool showHorizontalGrid_ = true;
    bool showVerticalTick = true;
    bool showHorizontalTick = true;
    bool showLegend = true;
    bool antialias = true;
};

class PlotSettingsDialog : public QDialog {
    Q_OBJECT
public:
    explicit PlotSettingsDialog(QWidget* parent = nullptr);
    ~PlotSettingsDialog();

    void setFrom(const PlotSettings& s);
    PlotSettings get() const;

private slots:
    void onAutoXChanged(bool on);
    void onAutoYChanged(bool on);

private:
    Ui::PlotSettingsDialog* ui;
    PlotSettings inPS;
};
