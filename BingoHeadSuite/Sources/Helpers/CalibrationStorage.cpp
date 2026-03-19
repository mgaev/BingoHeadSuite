#include "CalibrationStorage.h"
#include <QFile>
#include <QDir>
#include <QFileInfo>
#include <QJsonDocument>
#include <QJsonArray>

static QJsonArray vecFloatToJson(const std::vector<float> &v) {
  QJsonArray a;
  for (float x : v)
    a.append(double(x));
  return a;
}

static QJsonArray vecDoubleToJson(const std::vector<double>& v) {
  QJsonArray a;
  for (double x : v)
    a.append(x);
  return a;
}

static bool jsonToVecFloat(const QJsonArray& a, std::vector<float>& v) {
    v.resize(a.size());
    for (int i=0;i<a.size();++i) v[size_t(i)] = float(a[i].toDouble());
    return true;
}

static bool jsonToVecDouble(const QJsonArray& a, std::vector<double>& v) {
    v.resize(a.size());
    for (int i=0;i<a.size();++i) v[size_t(i)] = a[i].toDouble();
    return true;
}

QString CalibrationStorage::makeUniqueFilePath(const QString& folder,
                                         const QString& baseNoExt)
{
    QString path = folder + "/" + baseNoExt + ".json";
    if (!QFileInfo::exists(path)) return path;
    for (int i=1; i<100000; ++i) {
        QString cand = folder + "/" + baseNoExt + QString("_%1.json").arg(i);
        if (!QFileInfo::exists(cand)) return cand;
    }
    return QString();
}

QJsonObject CalibrationStorage::PutDutDataToJson(const DutCalibrationProfile &dut)
{
  auto putH = [&](const std::vector<float> &re, const std::vector<float> &im)->QJsonObject {
    QJsonObject h; h["re"] = vecFloatToJson(re); h["im"] = vecFloatToJson(im); return h;
    };

  QJsonObject dut_son;
  dut_son["L"] = vecFloatToJson(dut.L);
  dut_son["R"] = vecFloatToJson(dut.R);
  dut_son["H_F"] = putH(dut.H_re, dut.H_im);

  dut_son["targetMeanSpectrum"] = putH(dut.targetMeanSpectrum_re, dut.targetMeanSpectrum_im);
  dut_son["rawMeanSpectrum"] = putH(dut.rawMeanSpectrum_re, dut.rawMeanSpectrum_im);
  dut_son["calibratedMeanSpectrum"] = putH(dut.calibratedMeanSpectrum_re, dut.calibratedMeanSpectrum_im);

  dut_son["frameMeanSignedErrorPerBin"] = putH(dut.frameMeanSignedErrorPerBin_re, dut.frameMeanSignedErrorPerBin_im);
  dut_son["frameMeanAbsErrorPerBin"] = vecFloatToJson(dut.frameMeanAbsErrorPerBin);
  dut_son["frameRmsePerBin"] = vecFloatToJson(dut.frameRmsePerBin);

  dut_son["meanSpectrumSignedErrorPerBin"] = putH(dut.meanSpectrumSignedErrorPerBin_re, dut.meanSpectrumSignedErrorPerBin_im);
  dut_son["meanSpectrumAbsErrorPerBin"] = vecFloatToJson(dut.meanSpectrumAbsErrorPerBin);
  dut_son["meanSpectrumRmsePerBin"] = vecFloatToJson(dut.meanSpectrumRmsePerBin);

  dut_son["frameGlobalMae"] = dut.frameGlobalMae;
  dut_son["frameGlobalRmse"] = dut.frameGlobalRmse;
  dut_son["meanSpectrumGlobalMae"] = dut.meanSpectrumGlobalMae;
  dut_son["meanSpectrumGlobalRmse"] = dut.meanSpectrumGlobalRmse;

  return dut_son;
}

QJsonObject CalibrationStorage::toJson(const CalibrationProfile& p)
{
    QJsonObject root;
    root["version"]      = 1;
    root["timestamp"]    = p.timestamp;
    root["name"]         = p.name;
    root["location"]     = p.location;
    root["conditions"]   = p.conditions;
    root["description"]  = p.description;
    root["refChannel"]   = (p.refChannel==RefChannel::Left ? "Left" : "Right");
    root["dutMode"]      = (p.dutMode==DutMode::Same ? "Same" : "Different");
    root["sampleRate"]   = p.sampleRate;
    root["stimulusType"] = p.stimulusType;
    root["fftSize"]      = p.fftSize;
    root["spectrumSize"] = p.spectrumSize;

    root["dut1"] = PutDutDataToJson(p.dut1);

    if (p.dutMode == DutMode::Different) {

      root["dut2"] = PutDutDataToJson(p.dut2);
    }

    return root;
}


bool CalibrationStorage::GetDutDataFromJson(const QJsonObject&dut_son, DutCalibrationProfile &dut)
{
  auto readH = [&](const QJsonObject &h, std::vector<float> &re, std::vector<float> &im)->bool {
    if (h.isEmpty()) return false;
    jsonToVecFloat(h["re"].toArray(), re);
    jsonToVecFloat(h["im"].toArray(), im);
    return true;
    };

  jsonToVecFloat(dut_son["L"].toArray(), dut.L);
  jsonToVecFloat(dut_son["R"].toArray(), dut.R);
  readH(dut_son["H_F"].toObject(), dut.H_re, dut.H_im);

  readH(dut_son["targetMeanSpectrum"].toObject(), dut.targetMeanSpectrum_re, dut.targetMeanSpectrum_im);
  readH(dut_son["rawMeanSpectrum"].toObject(), dut.rawMeanSpectrum_re, dut.rawMeanSpectrum_im);
  readH(dut_son["calibratedMeanSpectrum"].toObject(), dut.calibratedMeanSpectrum_re, dut.calibratedMeanSpectrum_im);

  readH(dut_son["frameMeanSignedErrorPerBin"].toObject(), dut.frameMeanSignedErrorPerBin_re, dut.frameMeanSignedErrorPerBin_im);
  jsonToVecFloat(dut_son["frameMeanAbsErrorPerBin"].toArray(), dut.frameMeanAbsErrorPerBin);
  jsonToVecFloat(dut_son["frameRmsePerBin"].toArray(), dut.frameRmsePerBin);

  readH(dut_son["meanSpectrumSignedErrorPerBin"].toObject(), dut.meanSpectrumSignedErrorPerBin_re, dut.meanSpectrumSignedErrorPerBin_im);
  jsonToVecFloat(dut_son["meanSpectrumAbsErrorPerBin"].toArray(), dut.meanSpectrumAbsErrorPerBin);
  jsonToVecFloat(dut_son["meanSpectrumRmsePerBin"].toArray(), dut.meanSpectrumRmsePerBin);

  dut.frameGlobalMae = dut_son["frameGlobalMae"].toDouble();
  dut.frameGlobalRmse = dut_son["frameGlobalRmse"].toDouble();
  dut.meanSpectrumGlobalMae = dut_son["meanSpectrumGlobalMae"].toDouble();
  dut.meanSpectrumGlobalRmse = dut_son["meanSpectrumGlobalRmse"].toDouble();

  return true;
}

bool CalibrationStorage::fromJson(const QJsonObject& root, CalibrationProfile& out, QString* err)
{
    auto setErr=[&](const char* m){ if(err)*err=QString::fromLatin1(m); return false; };

    if (root["version"].toInt() != 1) return setErr("Unsupported version.");
    out.timestamp   = root["timestamp"].toString();
    out.name        = root["name"].toString();
    out.location    = root["location"].toString();
    out.conditions  = root["conditions"].toString();
    out.description = root["description"].toString();
    out.refChannel  = (root["refChannel"].toString()=="Right"? RefChannel::Right: RefChannel::Left);
    out.dutMode     = (root["dutMode"].toString()=="Different"? DutMode::Different: DutMode::Same);
    out.sampleRate  = root["sampleRate"].toInt();

    out.stimulusType = root["type"].toString();
    out.fftSize = root["fftSize"].toInt();
    out.spectrumSize = root["spectrumSize"].toInt();

    auto dut1 = root["dut1"].toObject();
    if (dut1.isEmpty()) return setErr("No dut1 recordings.");
    GetDutDataFromJson(dut1, out.dut1);



    auto dut2 = root["dut2"].toObject();
    if (dut2.isEmpty() && (out.dutMode != DutMode::Same)) return setErr("No dut2 recordings for Different mode.");
    GetDutDataFromJson(dut2, out.dut2);

    if (out.dut2.H_re.size() == 0 || out.dut2.H_im.size() == 0)
    {
      out.dut2 = out.dut1;
    }

    return true;
}

QString CalibrationStorage::saveToJson(const QString& calibrationFolder,
                                 const CalibrationProfile& p,
                                 QString* err)
{
    if (calibrationFolder.isEmpty() || !QDir(calibrationFolder).exists()) {
        if (err) *err = "Calibration folder is missing.";
        return {};
    }

    auto slug = [](QString s)->QString {
        s = s.trimmed().toLower();
        QString out; out.reserve(s.size());
        for (QChar c : s) {
            if (c.isLetterOrNumber()) out += c;
            else if (c.isSpace() || c==QChar('_') || c==QChar('-')) out += '_';
        }
        while (out.contains("__")) out.replace("__","_");
        if (out.endsWith('_')) out.chop(1);
        if (out.isEmpty()) out = "profile";
        return out;
    };
    QString base = QString("calibration_%1_%2").arg(p.timestamp, slug(p.name));
    QString full = makeUniqueFilePath(calibrationFolder, base);
    if (full.isEmpty()) { if (err) *err="Can't allocate filename."; return {}; }

    QJsonObject obj = toJson(p);
    QJsonDocument doc(obj);

    QFile f(full);
    if (!f.open(QIODevice::WriteOnly)) { if(err)*err="Can't open json for write."; return {}; }
    f.write(doc.toJson(QJsonDocument::Compact));
    f.close();
    return full;
}

bool CalibrationStorage::replaceToJson(const QString &paths,
  const CalibrationProfile &p,
  QString *err)
{
  if (paths.isEmpty()) 
  { 
    if (err) *err = "Can't allocate filename."; 
    return false; 
  }

  QJsonObject obj = toJson(p);
  QJsonDocument doc(obj);

  QFile f(paths);
  if (!f.open(QIODevice::WriteOnly)) 
  { 
    if (err)*err = "Can't open json for write."; 
    return false; 
  }

  f.write(doc.toJson(QJsonDocument::Compact));
  f.close();

  return true;
}

bool CalibrationStorage::loadFromJson(const QString& jsonPath,
                                CalibrationProfile& out,
                                QString* err)
{
    QFile f(jsonPath);
    if (!f.open(QIODevice::ReadOnly)) { if(err)*err="Can't open json."; return false; }
    auto data = f.readAll();
    f.close();

    QJsonParseError pe{};
    QJsonDocument doc = QJsonDocument::fromJson(data, &pe);
    if (pe.error != QJsonParseError::NoError || !doc.isObject()) {
        if (err) *err = "Invalid JSON.";
        return false;
    }
    return fromJson(doc.object(), out, err);
}
