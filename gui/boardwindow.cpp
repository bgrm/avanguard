#include "boardwindow.h"
#include "ui_boardwindow.h"

#include "fieldOpen.h"
#include "fieldClosedMarkable.h"
#include "fieldClosedForecast.h"
#include "backend.h"
#include "forecastThreads.h"
#include "solve/forecasterIterator.h"

#include <QThread>


BoardWindow::BoardWindow(Backend& backend, QWidget* parent)
    : QDialog(parent)
    , ui(new Ui::boardWindow)
    , backend(backend)
    , forecastWorker(backend)
    , forecastThread(QThread::create([&](){ forecastWorker.process(); }))
    , barWorker()
    , barThread(QThread::create([&](){ barWorker.process(); }))
{
    ui->setupUi(this);

    updateLcd(backend.coinsTotal() - backend.coinsMarked());
    setupFieldsMarkable();
    setupStackedWidget();
    setupWindowSize();
    setupForecasterThreads();
}

void BoardWindow::setupFieldsMarkable()
{
    auto grid = ui->gridLayout;

    for (auto [i, j] : coordinates())
    {
        if (backend.isOpened(i, j))
        {
            int digit = backend.coinsAround(i, j);

            grid->addWidget(new OpenField(digit), i, j);
        }

        else
        {
            bool marked = backend.isMarkedCoin(i, j);
            bool certain = backend.isCertainCoin(i, j);
            bool safe = backend.isSafe(i, j);

            grid->addWidget(new ClosedFieldMarkable(marked, certain, safe), i, j);
            connect(getFieldWidget(i, j), SIGNAL(coinsNumberChanged(int)), this, SLOT(updateLcd(int)));
        }
    }
}

void BoardWindow::setupStackedWidget()
{
    int closedFields = 0;
    applyToAllClosed([&](auto*) {
        ++closedFields;
    });

    if (closedFields == backend.coinsTotal())
        ui->stackedWidget->setCurrentWidget(ui->label);
}

void BoardWindow::setupWindowSize()
{
    static const auto WIDTH_OFFSET { 150 };
    static const auto HEIGHT_OFFSET { 300 };

    int cols = ui->gridLayout->columnCount(), rows = ui->gridLayout->rowCount();

    auto gridWidth = (cols + 1) * Field::FIELD_SIZE;
    auto gridHeight = (rows + 1) * Field::FIELD_SIZE;

    ui->scrollAreaWidgetContents->setFixedWidth(gridWidth);
    ui->scrollAreaWidgetContents->setFixedHeight(gridHeight);

    auto windowWidth = gridWidth + WIDTH_OFFSET;
    auto windowHeight = gridHeight + HEIGHT_OFFSET;

    resize(QSize(windowWidth, windowHeight));
}

void BoardWindow::setupForecasterThreads()
{
    forecastWorker.moveToThread(forecastThread);
    connect(&forecastWorker, &ForecastComputation::finished, this, &BoardWindow::forecastProvided);

    barWorker.moveToThread(barThread);
    connect(&barWorker, &ProgressBarAnimator::tick, ui->progressBar, &QProgressBar::setValue);

    forecastThread->start();
}

int BoardWindow::height() const
{
    return backend.boardRows();
}

int BoardWindow::width() const
{
    return backend.boardColumns();
}

QWidget* BoardWindow::getFieldWidget(int i, int j)
{
    return ui->gridLayout->itemAtPosition(i, j)->widget();
}

void BoardWindow::applyToAllClosed(std::function<void(ClosedFieldMarkable*)> op)
{
    for (auto [i, j] : coordinates())
        if (auto field = dynamic_cast <ClosedFieldMarkable*>(getFieldWidget(i, j)))
            op(field);
}

void BoardWindow::markCertainCoins()
{
    applyToAllClosed([](auto* closed) {
        if (closed->isMarked() xor closed->isCoinCertain())
            closed->remark();
    });
}

void BoardWindow::resetMarks()
{
    applyToAllClosed([](auto* closed) {
        if (closed->isMarkModified())
            closed->remark();
    });
}

void BoardWindow::onComputePbbs()
{
    ui->stackedWidget->setCurrentWidget(ui->progressBar);
    barThread->start();
    forecastRequested();
}

void BoardWindow::showForecastMode()
{
    markCertainCoins();
    hideInteractiveWidgets();
    setupFieldsWithForecast();
}

void BoardWindow::hideInteractiveWidgets()
{
    ui->pushButton_markCertain->setDisabled(true);
    ui->pushButton_reset->setDisabled(true);
    ui->stackedWidget->hide();
}

void BoardWindow::setupFieldsWithForecast()
{
    auto grid = ui->gridLayout;
    auto iter = backend.getForecasterIterator();

    for (auto [i, j] : coordinates())
    {
        if (backend.isOpened(i, j))
            continue;

        assert(getFieldWidget(i, j)->close());

        int p = iter++;
        bool greyout = backend.isClosedLocked(i, j);
        grid->addWidget(new ClosedFieldWithForecast(p, greyout), i, j);
    }
}

void BoardWindow::forecastProvided()
{
    gotForecast = true;
    if (needForecast and gotForecast)
        showForecastMode();
}

void BoardWindow::forecastRequested()
{
    needForecast = true;
    if (needForecast and gotForecast)
        showForecastMode();
}

void BoardWindow::updateLcd(int dx)
{
    int current = ui->lcdNumber->intValue();
    ui->lcdNumber->display(current + dx);
}

BoardWindow::~BoardWindow()
{
    disconnect(&forecastWorker, &ForecastComputation::finished, this, &BoardWindow::forecastProvided);
    disconnect(&barWorker, &ProgressBarAnimator::tick, ui->progressBar, &QProgressBar::setValue);

    delete barThread;
    delete forecastThread;
}
