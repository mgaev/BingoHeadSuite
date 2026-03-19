#include "calibrationdetailspanel.h"
#include <QPushButton>
#include "ui_CalibrationDetailsPanel.h"

CalibrationDetailsPanel::CalibrationDetailsPanel(QWidget* parent)
    : QWidget(parent), ui(new Ui::CalibrationDetailsPanel)
{
    ui->setupUi(this);

    ui->saveBtn->setIcon(QIcon(":/SaveProfile.png"));
    ui->revertBtn->setIcon(QIcon(":/Revert.png"));

    connect(ui->saveBtn, &QPushButton::clicked, this, &CalibrationDetailsPanel::onSave);
    connect(ui->revertBtn, &QPushButton::clicked, this, &CalibrationDetailsPanel::onRevert);

    m_lastPaths.clear();
}
CalibrationDetailsPanel::~CalibrationDetailsPanel(){ delete ui; }

void CalibrationDetailsPanel::setCalibrationData(const QString &paths){
  QString err;
  if (CalibrationStorage::loadFromJson(paths, m_lastLoaded, &err)) {
    m_lastPaths = paths;
    //
    ui->nameEdit->setText(m_lastLoaded.name);
    ui->locationEdit->setText(m_lastLoaded.location);
    ui->conditionsEdit->setText(m_lastLoaded.conditions);
    ui->descriptionEdit->setPlainText(m_lastLoaded.description);
  }
  else 
  {
    m_lastPaths.clear();
  }
}

void CalibrationDetailsPanel::onSave()
{
  if (!m_lastPaths.isEmpty())
  {
    m_lastLoaded.name = ui->nameEdit->text();
    m_lastLoaded.location = ui->locationEdit->text();
    m_lastLoaded.conditions = ui->conditionsEdit->text();
    m_lastLoaded.description = ui->descriptionEdit->toPlainText();

    QString err;
    CalibrationStorage::replaceToJson(m_lastPaths, m_lastLoaded, &err);
  }
}

void CalibrationDetailsPanel::onRevert()
{
  if (m_lastPaths.isEmpty())
  {
    ui->nameEdit->setText("");
    ui->locationEdit->setText("");
    ui->conditionsEdit->setText("");
    ui->descriptionEdit->setPlainText("");
  }
  else
  {
    ui->nameEdit->setText(m_lastLoaded.name);
    ui->locationEdit->setText(m_lastLoaded.location);
    ui->conditionsEdit->setText(m_lastLoaded.conditions);
    ui->descriptionEdit->setPlainText(m_lastLoaded.description);
  }
}
