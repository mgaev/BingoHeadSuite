#pragma once
#include <QString>
#include <QJsonObject>
#include <vector>
#include "CalibrationTypes.h"

struct DutCalibrationProfile
{
  // Calibration data
  std::vector<float> L, R;
  std::vector<float> H_re, H_im;

  // Evaluation data
  std::vector<float> targetMeanSpectrum_re;
  std::vector<float> targetMeanSpectrum_im;
  std::vector<float> rawMeanSpectrum_re;
  std::vector<float> rawMeanSpectrum_im;
  std::vector<float> calibratedMeanSpectrum_re;
  std::vector<float> calibratedMeanSpectrum_im;

  std::vector<float> frameMeanSignedErrorPerBin_re;
  std::vector<float> frameMeanSignedErrorPerBin_im;
  std::vector<float> frameMeanAbsErrorPerBin;
  std::vector<float> frameRmsePerBin;

  std::vector<float> meanSpectrumSignedErrorPerBin_re;
  std::vector<float> meanSpectrumSignedErrorPerBin_im;
  std::vector<float> meanSpectrumAbsErrorPerBin;
  std::vector<float> meanSpectrumRmsePerBin;

  float frameGlobalMae;
  float frameGlobalRmse;
  float meanSpectrumGlobalMae;
  float meanSpectrumGlobalRmse;
};

struct CalibrationProfile
{
    // ---- meta ----
    QString name;
    QString location;
    QString conditions;
    QString description;
    QString timestamp;   // yyyyMMdd_HHmmss
    RefChannel refChannel = RefChannel::Left;
    DutMode    dutMode    = DutMode::Same;

    int sampleRate = 48000;

    QString stimulusType;
    QJsonObject stimulusParams;

    int fftSize = 0;
    int spectrumSize = 0;

    DutCalibrationProfile dut1;
    DutCalibrationProfile dut2;
};

class CalibrationStorage
{
public:
    static QString saveToJson(const QString& calibrationFolder,
                              const CalibrationProfile& p,
                              QString* err = nullptr);

    static bool replaceToJson(const QString& paths,
                              const CalibrationProfile& p,
                              QString* err = nullptr);

    static bool loadFromJson(const QString& jsonPath,
                             CalibrationProfile& out,
                             QString* err = nullptr);

private:
    static QString makeUniqueFilePath(const QString& folder,
                                      const QString& baseNameNoExt);

    static QJsonObject PutDutDataToJson(const DutCalibrationProfile &dut);
    static QJsonObject toJson(const CalibrationProfile& p);

    static bool GetDutDataFromJson(const QJsonObject &dut_son, DutCalibrationProfile &dut);
    static bool fromJson(const QJsonObject& obj, CalibrationProfile& out, QString* err);
};
