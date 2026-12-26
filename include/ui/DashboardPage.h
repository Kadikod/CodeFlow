#pragma once

#include <QWidget>

#include <memory>

class QLayout;

namespace codeflow {

class RecentAlgorithms;

class DashboardPage : public QWidget {
    Q_OBJECT

public:
    explicit DashboardPage(QWidget* parent = nullptr);
    ~DashboardPage() override;

signals:
    void sectionRequested(int section);

private:
    QWidget* makeIntro();
    QLayout* makeStats();
    QWidget* makeRecent();
    QLayout* makeQuickAccess();
    QWidget* statCard(const QString& caption, const QString& value, const QString& hint);

    std::unique_ptr<RecentAlgorithms> recent_;
};

}  // namespace codeflow
