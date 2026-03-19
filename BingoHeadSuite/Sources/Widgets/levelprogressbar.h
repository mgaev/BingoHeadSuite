#pragma once
#include <QProgressBar>
#include <QColor>

class LevelProgressBar : public QProgressBar
{
    Q_OBJECT
    Q_PROPERTY(double lowThreshold  READ lowThreshold  WRITE setLowThreshold)
    Q_PROPERTY(double highThreshold READ highThreshold WRITE setHighThreshold)
    Q_PROPERTY(QColor lowColor      READ lowColor      WRITE setLowColor)
    Q_PROPERTY(QColor midColor      READ midColor      WRITE setMidColor)
    Q_PROPERTY(QColor highColor     READ highColor     WRITE setHighColor)
    Q_PROPERTY(QColor trackColor    READ trackColor    WRITE setTrackColor)
    Q_PROPERTY(int    radius        READ radius        WRITE setRadius)

public:
    explicit LevelProgressBar(QWidget* parent=nullptr);

    double lowThreshold()  const { return m_low;  }
    double highThreshold() const { return m_high; }
    void setLowThreshold(double v);
    void setHighThreshold(double v);

    QColor lowColor()   const { return m_lowColor;  }
    QColor midColor()   const { return m_midColor;  }
    QColor highColor()  const { return m_highColor; }
    QColor trackColor() const { return m_trackColor;}
    void setLowColor(const QColor& c)   { m_lowColor = c;  update(); }
    void setMidColor(const QColor& c)   { m_midColor = c;  update(); }
    void setHighColor(const QColor& c)  { m_highColor = c; update(); }
    void setTrackColor(const QColor& c) { m_trackColor = c;update(); }

    int  radius() const { return m_radius; }
    void setRadius(int r) { m_radius = r; update(); }

protected:
    void paintEvent(QPaintEvent* e) override;

private:
    QColor colorForValue(double t) const;

private:
    double m_low  = 0.5;
    double m_high = 0.8;

    QColor m_lowColor  = QColor("#00d14a");
    QColor m_midColor  = QColor("#ffd400");
    QColor m_highColor = QColor("#ff3b30");

    QColor m_trackColor = QColor(35,35,35);
    int    m_radius = 8;
};
