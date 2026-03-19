#include "plotsettingsdialog.h"
#include "ui_PlotSettingsDialog.h"

PlotSettingsDialog::PlotSettingsDialog(QWidget* parent)
    : QDialog(parent), ui(new Ui::PlotSettingsDialog)
{
  ui->setupUi(this);

  setWindowFlags(Qt::WindowTitleHint | Qt::WindowSystemMenuHint | Qt::WindowCloseButtonHint | Qt::Dialog);

  connect(ui->chkAutoX, &QCheckBox::toggled, this, &PlotSettingsDialog::onAutoXChanged);
  connect(ui->chkAutoY, &QCheckBox::toggled, this, &PlotSettingsDialog::onAutoYChanged);

  connect(ui->btnOk, &QPushButton::clicked, this, &QDialog::accept);
  connect(ui->btnCancel, &QPushButton::clicked, this, &QDialog::reject);
}

PlotSettingsDialog::~PlotSettingsDialog(){ delete ui; }

void PlotSettingsDialog::setFrom(const PlotSettings& s)
{
  inPS = s;

  ui->chkAutoX->setChecked(s.autoX);
  if (s.autoX) {
    ui->spinMinX->setValue(s.minXauto);
    ui->spinMaxX->setValue(s.maxXauto);
  } else {
    ui->spinMinX->setValue(s.minXcurrent);
    ui->spinMaxX->setValue(s.maxXcurrent);
  }
  onAutoXChanged(s.autoX);

  ui->chkAutoY->setChecked(s.autoY);
  if (s.autoY) {
    ui->spinMinY->setValue(s.minYauto);
    ui->spinMaxY->setValue(s.maxYauto);
  } else {
    ui->spinMinY->setValue(s.minYcurrent);
    ui->spinMaxY->setValue(s.maxYcurrent);
  }
  onAutoYChanged(s.autoY);

  ui->chkShowVerticalGrid->setChecked(s.showVerticalGrid_);
  ui->chkShowHorizontalGrid->setChecked(s.showHorizontalGrid_);
  ui->chkShowVerticalTick->setChecked(s.showVerticalTick);
  ui->chkShowHorizontalTick->setChecked(s.showHorizontalTick);
  ui->chkShowLegend->setChecked(s.showLegend);
  ui->chkAntialias->setChecked(s.antialias);
}

PlotSettings PlotSettingsDialog::get() const
{
  PlotSettings s;
  
  s.autoX = ui->chkAutoX->isChecked();
  if (s.autoX) {
    s.minXcurrent = inPS.minXauto;
    s.maxXcurrent = inPS.maxXauto;
  } else {
    s.minXcurrent = ui->spinMinX->value();
    s.maxXcurrent = ui->spinMaxX->value();
  }

  s.autoY = ui->chkAutoY->isChecked();
  if (s.autoY) {
    s.minYcurrent = inPS.minYauto;
    s.maxYcurrent = inPS.maxYauto;
  } else {
    s.minYcurrent = ui->spinMinY->value();
    s.maxYcurrent = ui->spinMaxY->value();
  }

  s.showVerticalGrid_ = ui->chkShowVerticalGrid->isChecked();
  s.showHorizontalGrid_ = ui->chkShowHorizontalGrid->isChecked();
  s.showVerticalTick = ui->chkShowVerticalTick->isChecked();
  s.showHorizontalTick = ui->chkShowHorizontalTick->isChecked();
  s.showLegend = ui->chkShowLegend->isChecked();
  s.antialias = ui->chkAntialias->isChecked();

  return s;
}

void PlotSettingsDialog::onAutoXChanged(bool on)
{
  ui->spinMinX->setEnabled(!on);
  ui->spinMaxX->setEnabled(!on);
}

void PlotSettingsDialog::onAutoYChanged(bool on)
{
  ui->spinMinY->setEnabled(!on);
  ui->spinMaxY->setEnabled(!on);
}
