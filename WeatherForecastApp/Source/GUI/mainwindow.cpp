#include "GUI/mainwindow.h"

#include "Data/Data.h"
#include "Json/Rapidjson.h"
#include "Networking/Curl.h"
#include "ui_mainwindow.h"

#include <QtCharts/QBarCategoryAxis>
#include <QtCharts/QChart>
#include <QtCharts/QLegend>
#include <QtCharts/QLineSeries>
#include <QtCharts/QValueAxis>

#include <QColor>
#include <QDate>
#include <QGraphicsScene>
#include <QMessageBox>
#include <QPainter>
#include <QPen>
#include <QResizeEvent>
#include <QStringList>

#include <algorithm>
#include <cmath>
#include <exception>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setWindowTitle(QStringLiteral("Weather Forecast"));

    for (const std::string& city : cities_.GetCities()) {
        ui->cityComboBox->addItem(QString::fromStdString(city));
    }

    ui->dateLabel->setText(QDate::currentDate().toString(QStringLiteral("yyyy-MM-dd")));
    ui->weatherLabel->setText(QStringLiteral("-- °C"));

    chartScene_ = new QGraphicsScene(ui->graphicsView);
    ui->graphicsView->setScene(chartScene_);
    ui->graphicsView->setRenderHint(QPainter::Antialiasing);

    connect(ui->weatherButton, &QPushButton::clicked, this, &MainWindow::GetWeather);
    statusBar()->showMessage(QStringLiteral("Choose a city, then select Get Weather"));
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::GetWeather()
{
    ui->weatherButton->setEnabled(false);
    ui->weatherButton->setText(QStringLiteral("Loading…"));
    statusBar()->showMessage(QStringLiteral("Retrieving the latest forecast…"));

    try {
        const std::string cityName = ui->cityComboBox->currentText().toStdString();
        const auto axis = cities_.GetAxis(cityName);

        Data data;
        Curl curl(axis.first, axis.second, &data);

        if (curl.Curl_Init() != CurlStatus::Ok
            || curl.Curl_Setup() != CurlStatus::Ok
            || curl.Curl_Perform() != CurlStatus::Ok) {
            ShowError(QString::fromStdString(curl.GetLastError()));
            ui->weatherButton->setEnabled(true);
            ui->weatherButton->setText(QStringLiteral("Get Weather"));
            return;
        }

        Rapidjson json(data.GetResponse());
        if (!json.IsValid()) {
            ShowError(QString::fromStdString(json.GetError()));
            ui->weatherButton->setEnabled(true);
            ui->weatherButton->setText(QStringLiteral("Get Weather"));
            return;
        }

        ui->weatherLabel->setText(
            QStringLiteral("%1 °C").arg(json.GetCurrentTemperature(), 0, 'f', 1));

        DrawChart(json.GetDates(),
                  json.GetMaxTemperatures(),
                  json.GetMinTemperatures());

        statusBar()->showMessage(
            QStringLiteral("Forecast updated for %1").arg(ui->cityComboBox->currentText()));
    } catch (const std::exception& exception) {
        ShowError(QString::fromUtf8(exception.what()));
    }

    ui->weatherButton->setEnabled(true);
    ui->weatherButton->setText(QStringLiteral("Get Weather"));
}

void MainWindow::DrawChart(const std::vector<std::string>& dates,
                           const std::vector<double>& maximumTemperatures,
                           const std::vector<double>& minimumTemperatures)
{
    if (dates.empty() || dates.size() != maximumTemperatures.size()
        || dates.size() != minimumTemperatures.size()) {
        ShowError(QStringLiteral("The forecast data cannot be plotted"));
        return;
    }

    chartScene_->clear();
    chart_ = new QChart;
    chart_->setTheme(QChart::ChartThemeDark);
    chart_->setTitle(QStringLiteral("7-Day Weather Forecast"));
    chart_->setAnimationOptions(QChart::SeriesAnimations);
    chart_->legend()->setAlignment(Qt::AlignBottom);

    auto* maximumSeries = new QLineSeries;
    maximumSeries->setName(QStringLiteral("Max Temperature"));
    auto* minimumSeries = new QLineSeries;
    minimumSeries->setName(QStringLiteral("Min Temperature"));

    for (std::size_t index = 0; index < dates.size(); ++index) {
        maximumSeries->append(static_cast<qreal>(index), maximumTemperatures[index]);
        minimumSeries->append(static_cast<qreal>(index), minimumTemperatures[index]);
    }

    QPen maximumPen(QColor(QStringLiteral("#8b0000")));
    maximumPen.setWidth(4);
    maximumSeries->setPen(maximumPen);
    maximumSeries->setPointsVisible(true);

    QPen minimumPen(QColor(QStringLiteral("#00008b")));
    minimumPen.setWidth(4);
    minimumSeries->setPen(minimumPen);
    minimumSeries->setPointsVisible(true);

    chart_->addSeries(maximumSeries);
    chart_->addSeries(minimumSeries);

    QStringList categories;
    for (const std::string& dateText : dates) {
        const QDate date = QDate::fromString(QString::fromStdString(dateText), Qt::ISODate);
        categories.append(date.isValid()
                              ? date.toString(QStringLiteral("dd MMM"))
                              : QString::fromStdString(dateText));
    }

    auto* dateAxis = new QBarCategoryAxis;
    dateAxis->append(categories);
    dateAxis->setTitleText(QStringLiteral("Date"));

    const auto minValue = std::min_element(minimumTemperatures.begin(),
                                           minimumTemperatures.end());
    const auto maxValue = std::max_element(maximumTemperatures.begin(),
                                           maximumTemperatures.end());

    auto* temperatureAxis = new QValueAxis;
    temperatureAxis->setTitleText(QStringLiteral("Temperature (°C)"));
    temperatureAxis->setLabelFormat(QStringLiteral("%.1f"));
    temperatureAxis->setRange(std::floor(*minValue - 2.0), std::ceil(*maxValue + 2.0));

    chart_->addAxis(dateAxis, Qt::AlignBottom);
    chart_->addAxis(temperatureAxis, Qt::AlignLeft);
    maximumSeries->attachAxis(dateAxis);
    maximumSeries->attachAxis(temperatureAxis);
    minimumSeries->attachAxis(dateAxis);
    minimumSeries->attachAxis(temperatureAxis);

    chartScene_->addItem(chart_);
    ResizeChart();
}

void MainWindow::ShowError(const QString& message)
{
    statusBar()->showMessage(QStringLiteral("Weather update failed"));
    QMessageBox::warning(this, QStringLiteral("Weather Forecast"), message);
}

void MainWindow::resizeEvent(QResizeEvent* event)
{
    QMainWindow::resizeEvent(event);
    ResizeChart();
}

void MainWindow::ResizeChart()
{
    if (chart_ != nullptr && ui != nullptr && ui->graphicsView != nullptr) {
        chart_->resize(ui->graphicsView->viewport()->size());
    }
}
