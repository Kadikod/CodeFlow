#include "ui/MainWindow.h"

#include "core/AppSection.h"
#include "core/ExecutionController.h"
#include "core/ExecutionStep.h"
#include "ui/ComparisonPage.h"
#include "ui/DashboardPage.h"
#include "ui/DataStructuresPage.h"
#include "ui/GraphPage.h"
#include "ui/SearchingPage.h"
#include "ui/SortingPage.h"
#include "ui/widgets/ExecutionToolbar.h"

#include <QCloseEvent>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QScreen>
#include <QSettings>
#include <QShortcut>
#include <QShowEvent>
#include <QSignalBlocker>
#include <QSplitter>
#include <QStackedWidget>
#include <QStatusBar>
#include <QVBoxLayout>

#include <algorithm>

namespace codeflow {
namespace {

struct SectionCopy {
    const char* title;
    const char* body;
};

SectionCopy copyFor(int index) {
    static constexpr SectionCopy copies[] = {
        {"Dashboard",
         "The home page shows how many algorithms and data structures are implemented, "
         "what you have run recently, and shortcuts into each module."},
        {"Sorting Algorithms",
         "Five sorts will record every comparison, swap, and write. Step backward to see "
         "the earlier array snapshot. Nothing is sorted in this build."},
        {"Searching Algorithms",
         "Linear Search and Binary Search will report comparisons, iterations, and the "
         "target index. Binary Search will not sort the array unless you confirm it."},
        {"Graph Algorithms",
         "Breadth-first search, depth-first search, and Dijkstra will run on an adjacency "
         "list you build in the editor. Positive weights only. At most 30 vertices."},
        {"Data Structures",
         "Stack, circular queue, and binary search tree operations will update a model "
         "first and a drawing second. The queue wraps around instead of shifting elements."},
        {"Algorithm Comparison",
         "Selected sorts will receive identical copies of one array. Timing uses a steady "
         "clock and reports the median of at least five runs."},
    };
    if (index < 0 || index >= static_cast<int>(AppSection::Count)) {
        return copies[0];
    }
    return copies[index];
}

}  // namespace

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
    , controller_(new ExecutionController(this)) {
    buildUi();
    connectSignals();
    installShortcuts();
    restoreSection();
    refreshTransport();
    statusBar()->showMessage(tr("Ready"));
}

void MainWindow::buildUi() {
    resize(1440, 900);
    setMinimumSize(1100, 700);
    setWindowTitle(QStringLiteral("CodeFlow"));

    auto* central = new QWidget(this);
    central->setObjectName(QStringLiteral("root"));
    auto* root = new QVBoxLayout(central);
    root->setContentsMargins(0, 0, 0, 0);
    root->setSpacing(0);

    buildHeader(root);
    buildSidebar();
    buildPages();

    auto* splitter = new QSplitter(Qt::Horizontal, central);
    splitter->setChildrenCollapsible(false);
    splitter->addWidget(navigation_);
    splitter->addWidget(pages_);
    splitter->addWidget(buildInfoPanel());
    splitter->setStretchFactor(1, 1);
    splitter->setSizes({240, 860, 300});
    root->addWidget(splitter, 1);

    toolbar_ = new ExecutionToolbar(central);
    root->addWidget(toolbar_);
    setCentralWidget(central);
}

void MainWindow::buildHeader(QLayout* layout) {
    auto* header = new QWidget(this);
    header->setObjectName(QStringLiteral("header"));
    auto* row = new QHBoxLayout(header);
    row->setContentsMargins(20, 14, 20, 14);

    auto* brand = new QLabel(tr("CodeFlow"), header);
    brand->setObjectName(QStringLiteral("brand"));
    auto* tagline = new QLabel(tr("Interactive algorithms and data structures"), header);
    tagline->setObjectName(QStringLiteral("tagline"));
    row->addWidget(brand);
    row->addSpacing(16);
    row->addWidget(tagline);
    row->addStretch();
    layout->addWidget(header);
}

void MainWindow::buildSidebar() {
    navigation_ = new QListWidget(this);
    navigation_->setObjectName(QStringLiteral("sidebar"));
    navigation_->setAccessibleName(tr("Application sections"));
    navigation_->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    navigation_->setFrameShape(QFrame::NoFrame);
    navigation_->setMinimumWidth(210);
    navigation_->addItem(tr("Dashboard"));
    navigation_->addItem(tr("Sorting Algorithms"));
    navigation_->addItem(tr("Searching Algorithms"));
    navigation_->addItem(tr("Graph Algorithms"));
    navigation_->addItem(tr("Data Structures"));
    navigation_->addItem(tr("Algorithm Comparison"));
}

void MainWindow::buildPages() {
    pages_ = new QStackedWidget(this);
    dashboard_ = new DashboardPage(pages_);
    pages_->addWidget(dashboard_);
    pages_->addWidget(new SortingPage(pages_));
    pages_->addWidget(new SearchingPage(pages_));
    pages_->addWidget(new GraphPage(pages_));
    pages_->addWidget(new DataStructuresPage(pages_));
    pages_->addWidget(new ComparisonPage(pages_));
}

QWidget* MainWindow::buildInfoPanel() {
    auto* panel = new QWidget(this);
    panel->setObjectName(QStringLiteral("infoPanel"));
    panel->setMinimumWidth(250);
    auto* layout = new QVBoxLayout(panel);
    layout->setContentsMargins(20, 20, 20, 20);
    layout->setSpacing(10);

    auto* kicker = new QLabel(tr("Information"), panel);
    kicker->setObjectName(QStringLiteral("muted"));
    infoTitle_ = new QLabel(panel);
    infoTitle_->setObjectName(QStringLiteral("sectionHeading"));
    infoTitle_->setWordWrap(true);
    infoBody_ = new QLabel(panel);
    infoBody_->setObjectName(QStringLiteral("bodyText"));
    infoBody_->setWordWrap(true);
    infoBody_->setTextInteractionFlags(Qt::TextSelectableByMouse);
    infoStatus_ = new QLabel(panel);
    infoStatus_->setObjectName(QStringLiteral("milestone"));
    infoStatus_->setWordWrap(true);

    auto* note = new QLabel(
        tr("Milestone 1 builds the window and the execution model. Algorithm code is not in this version."),
        panel);
    note->setObjectName(QStringLiteral("muted"));
    note->setWordWrap(true);

    layout->addWidget(kicker);
    layout->addWidget(infoTitle_);
    layout->addWidget(infoBody_);
    layout->addWidget(infoStatus_);
    layout->addStretch();
    layout->addWidget(note);
    return panel;
}

void MainWindow::connectSignals() {
    connect(navigation_, &QListWidget::currentRowChanged, this, &MainWindow::showPage);
    connect(dashboard_, &DashboardPage::sectionRequested, this, [this](int section) {
        navigation_->setCurrentRow(section);
    });
    connect(toolbar_, &ExecutionToolbar::playRequested, this, &MainWindow::onPlay);
    connect(toolbar_, &ExecutionToolbar::pauseRequested, this, &MainWindow::onPause);
    connect(toolbar_, &ExecutionToolbar::nextRequested, this, &MainWindow::onNext);
    connect(toolbar_, &ExecutionToolbar::previousRequested, this, &MainWindow::onPrevious);
    connect(toolbar_, &ExecutionToolbar::restartRequested, this, &MainWindow::onRestart);
    connect(toolbar_, &ExecutionToolbar::intervalChanged, controller_, &ExecutionController::setIntervalMs);
    connect(controller_, &ExecutionController::stateChanged, this, &MainWindow::refreshTransport);
    connect(controller_, &ExecutionController::playbackFinished, this, [this] {
        statusBar()->showMessage(tr("Playback finished."));
    });
    controller_->setIntervalMs(250);
}

void MainWindow::installShortcuts() {
    const struct Binding {
        Qt::Key key;
        void (MainWindow::*slot)();
    } bindings[] = {
        {Qt::Key_F5, &MainWindow::onPlay},
        {Qt::Key_F6, &MainWindow::onPause},
        {Qt::Key_F7, &MainWindow::onPrevious},
        {Qt::Key_F8, &MainWindow::onNext},
        {Qt::Key_F9, &MainWindow::onRestart},
    };
    for (const Binding& binding : bindings) {
        auto* shortcut = new QShortcut(QKeySequence(binding.key), this);
        shortcut->setContext(Qt::ApplicationShortcut);
        connect(shortcut, &QShortcut::activated, this, binding.slot);
    }
}

void MainWindow::restoreSection() {
    QSettings settings(
        QSettings::IniFormat,
        QSettings::UserScope,
        QStringLiteral("CodeFlow"),
        QStringLiteral("CodeFlow"));
    int index = settings.value(QStringLiteral("ui/lastSection"), 0).toInt();
    if (index < 0 || index >= pages_->count()) {
        index = 0;
    }
    const QSignalBlocker blocker(navigation_);
    navigation_->setCurrentRow(index);
    showPage(index);
}

void MainWindow::showPage(int index) {
    if (pages_ == nullptr || index < 0 || index >= pages_->count()) {
        return;
    }
    pages_->setCurrentIndex(index);
    const SectionCopy copy = copyFor(index);
    infoTitle_->setText(tr(copy.title));
    infoBody_->setText(tr(copy.body));
    statusBar()->showMessage(tr("Showing %1").arg(infoTitle_->text()));
    saveSection(index);
}

void MainWindow::refreshTransport() {
    const TracePlayer& player = controller_->player();
    const int current = player.empty() ? 0 : player.index();
    const int last = player.empty() ? 0 : player.size() - 1;
    toolbar_->setStepIndicator(current, last);
    toolbar_->setPlaybackText(controller_->playing() ? tr("Playing") : tr("Paused"));
    const ExecutionStep* step = player.current();
    if (step == nullptr || step->description.empty()) {
        infoStatus_->setText(tr("No execution trace is loaded."));
        return;
    }
    const std::string_view label = operationTypeLabel(step->operation);
    infoStatus_->setText(tr("%1: %2")
                             .arg(QString::fromUtf8(label.data(), static_cast<qsizetype>(label.size())),
                                  QString::fromStdString(step->description)));
}

void MainWindow::saveSection(int index) const {
    if (pages_ == nullptr || index < 0 || index >= pages_->count()) {
        return;
    }
    QSettings settings(
        QSettings::IniFormat,
        QSettings::UserScope,
        QStringLiteral("CodeFlow"),
        QStringLiteral("CodeFlow"));
    settings.setValue(QStringLiteral("ui/lastSection"), index);
    settings.sync();
}

void MainWindow::onPlay() {
    const TracePlayer& player = controller_->player();
    if (player.empty()) {
        statusBar()->showMessage(tr("Nothing to play yet. Execute an algorithm to build a trace."));
        return;
    }
    if (player.atEnd()) {
        statusBar()->showMessage(tr("Playback is at the final step. Restart to play it again."));
        return;
    }
    if (controller_->playing()) {
        statusBar()->showMessage(tr("Playback is already running."));
        return;
    }
    controller_->play();
    statusBar()->showMessage(tr("Playing."));
}

void MainWindow::onPause() {
    if (!controller_->playing()) {
        statusBar()->showMessage(tr("Playback is already paused."));
        return;
    }
    controller_->pause();
    statusBar()->showMessage(tr("Paused."));
}

void MainWindow::onNext() {
    if (controller_->player().empty()) {
        statusBar()->showMessage(tr("Nothing to play yet. Execute an algorithm to build a trace."));
        return;
    }
    if (controller_->player().atEnd()) {
        statusBar()->showMessage(tr("Already at the final step."));
        return;
    }
    controller_->nextStep();
}

void MainWindow::onPrevious() {
    if (controller_->player().empty()) {
        statusBar()->showMessage(tr("Nothing to play yet. Execute an algorithm to build a trace."));
        return;
    }
    if (controller_->player().index() == 0) {
        statusBar()->showMessage(tr("Already at the original input."));
        return;
    }
    controller_->previousStep();
}

void MainWindow::onRestart() {
    if (controller_->player().empty()) {
        statusBar()->showMessage(tr("Nothing to restart yet."));
        return;
    }
    controller_->restart();
    statusBar()->showMessage(tr("Returned to the original input."));
}

void MainWindow::showEvent(QShowEvent* event) {
    QMainWindow::showEvent(event);
    fitToAvailableScreen();
}

void MainWindow::fitToAvailableScreen() {
    if (screenFitted_ || screen() == nullptr) {
        return;
    }
    screenFitted_ = true;
    const QRect available = screen()->availableGeometry();
    const int frameWidth = std::max(0, frameGeometry().width() - width());
    const int frameHeight = std::max(0, frameGeometry().height() - height());
    const int fittedWidth = std::min(1440, available.width() - frameWidth);
    const int fittedHeight = std::min(900, available.height() - frameHeight);
    resize(std::max(1100, fittedWidth), std::max(700, fittedHeight));

    QRect frame = frameGeometry();
    int x = available.x();
    int y = available.y();
    if (frame.width() > available.width()) {
        x = available.x();
    }
    if (y + frame.height() > available.bottom()) {
        y = std::max(available.y(), available.bottom() - frame.height() + 1);
    }
    move(x, y);
}

void MainWindow::closeEvent(QCloseEvent* event) {
    if (navigation_ != nullptr) {
        saveSection(navigation_->currentRow());
    }
    QMainWindow::closeEvent(event);
}

}  // namespace codeflow
