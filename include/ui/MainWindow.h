#pragma once

#include <QMainWindow>

class QCloseEvent;
class QLabel;
class QLayout;
class QListWidget;
class QShowEvent;
class QStackedWidget;

namespace codeflow {

class DashboardPage;
class ExecutionController;
class ExecutionToolbar;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

protected:
    void showEvent(QShowEvent* event) override;
    void closeEvent(QCloseEvent* event) override;

private:
    void buildUi();
    void buildHeader(QLayout* layout);
    void buildSidebar();
    void buildPages();
    QWidget* buildInfoPanel();
    void connectSignals();
    void installShortcuts();
    void restoreSection();
    void showPage(int index);
    void refreshTransport();
    void saveSection(int index) const;
    void fitToAvailableScreen();

    void onPlay();
    void onPause();
    void onNext();
    void onPrevious();
    void onRestart();

    QListWidget* navigation_ = nullptr;
    QStackedWidget* pages_ = nullptr;
    QLabel* infoTitle_ = nullptr;
    QLabel* infoBody_ = nullptr;
    QLabel* infoStatus_ = nullptr;
    ExecutionToolbar* toolbar_ = nullptr;
    DashboardPage* dashboard_ = nullptr;
    ExecutionController* controller_ = nullptr;
    bool screenFitted_ = false;
};

}  // namespace codeflow
