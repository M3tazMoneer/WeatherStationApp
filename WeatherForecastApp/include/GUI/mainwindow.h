#pragma once

#include "Cities/Cities.h"

#include <QtCharts/QChart>

#include <QMainWindow>
#include <QString>

#include <string>
#include <vector>

#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
QT_CHARTS_USE_NAMESPACE
#endif

class QGraphicsScene;
class QResizeEvent;

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow final : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override;

protected:
    void resizeEvent(QResizeEvent* event) override;

private slots:
    void GetWeather();

private:
    void DrawChart(const std::vector<std::string>& dates,
                   const std::vector<double>& maximumTemperatures,
                   const std::vector<double>& minimumTemperatures);
    void ShowError(const QString& message);
    void ResizeChart();

    Ui::MainWindow* ui = nullptr;
    Cities cities_;
    QGraphicsScene* chartScene_ = nullptr;
    QChart* chart_ = nullptr;
};
