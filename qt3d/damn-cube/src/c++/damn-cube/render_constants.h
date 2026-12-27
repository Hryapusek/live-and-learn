#pragma once

#include <QObject>
#include <QVector3D>

class RenderConstants : public QObject
{
  Q_OBJECT

  Q_PROPERTY(float unitsPerMeter READ unitsPerMeter CONSTANT FINAL)

 public:
  explicit RenderConstants(QObject* parent = nullptr)
    : QObject(parent)
  {}

  static constexpr float kUnitsPerMeter = 100.0f;

  float unitsPerMeter() const noexcept { return kUnitsPerMeter; }

  Q_INVOKABLE QVector3D toRenderUnits(QVector3D const& meters) const
  {
    return meters * kUnitsPerMeter;
  }

  Q_INVOKABLE QVector3D toMeters(QVector3D const& units) const { return units / kUnitsPerMeter; }
};
