#include "ui/DashboardPage.h"

#include "core/AlgorithmMetadata.h"
#include "core/AppSection.h"
#include "services/RecentAlgorithms.h"

#include <QFrame>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QPushButton>
#include <QVBoxLayout>

namespace codeflow {
namespace {

QPushButton* quickCard(const QString& label, const QString& tip, QWidget* parent) {
    auto* button = new QPushButton(label, parent);
    button->setObjectName(QStringLiteral("cardButton"));
    button->setToolTip(tip);
    button->setCursor(Qt::PointingHandCursor);
    return button;
}

}  // namespace

DashboardPage::DashboardPage(QWidget* parent)
    : QWidget(parent)
    , recent_(std::make_unique<RecentAlgorithms>()) {
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(28, 24, 28, 24);
    layout->setSpacing(18);
    layout->addWidget(makeIntro());
    layout->addLayout(makeStats());
    layout->addWidget(makeRecent());
    layout->addLayout(makeQuickAccess());
    layout->addStretch();
}

DashboardPage::~DashboardPage() = default;

QWidget* DashboardPage::makeIntro() {
    auto* box = new QWidget(this);
    auto* layout = new QVBoxLayout(box);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(8);

    auto* title = new QLabel(tr("Welcome to CodeFlow"), box);
    title->setObjectName(QStringLiteral("pageTitle"));

    auto* body = new QLabel(
        tr("CodeFlow is a desktop workspace for learning algorithms and data structures. "
           "You configure an input, run an algorithm written in this application, and step through "
           "the operations that algorithm actually performed."),
        box);
    body->setObjectName(QStringLiteral("bodyText"));
    body->setWordWrap(true);

    layout->addWidget(title);
    layout->addWidget(body);
    return box;
}

QWidget* DashboardPage::statCard(const QString& caption, const QString& value, const QString& hint) {
    auto* card = new QFrame(this);
    card->setObjectName(QStringLiteral("statCard"));
    auto* layout = new QVBoxLayout(card);
    auto* captionLabel = new QLabel(caption, card);
    captionLabel->setObjectName(QStringLiteral("muted"));
    auto* valueLabel = new QLabel(value, card);
    valueLabel->setObjectName(QStringLiteral("statValue"));
    auto* hintLabel = new QLabel(hint, card);
    hintLabel->setObjectName(QStringLiteral("muted"));
    layout->addWidget(captionLabel);
    layout->addWidget(valueLabel);
    layout->addWidget(hintLabel);
    return card;
}

QLayout* DashboardPage::makeStats() {
    auto* row = new QHBoxLayout;
    row->setSpacing(12);
    row->addWidget(statCard(
        tr("Algorithms"),
        QString::number(implementedAlgorithmCount()),
        tr("%1 planned").arg(plannedAlgorithmCount())));
    row->addWidget(statCard(
        tr("Data structures"),
        QString::number(implementedStructureCount()),
        tr("%1 planned").arg(plannedStructureCount())));
    row->addWidget(statCard(
        tr("Recent runs"),
        QString::number(recent_->entries().size()),
        tr("Stored on this computer")));
    return row;
}

QWidget* DashboardPage::makeRecent() {
    auto* box = new QWidget(this);
    auto* layout = new QVBoxLayout(box);
    layout->setContentsMargins(0, 0, 0, 0);
    auto* title = new QLabel(tr("Recently executed"), box);
    title->setObjectName(QStringLiteral("sectionHeading"));
    layout->addWidget(title);

    const QList<RecentAlgorithms::Entry> entries = recent_->entries();
    if (entries.isEmpty()) {
        auto* empty = new QLabel(
            tr("No algorithms have been executed yet. When you run one, it will be listed here."),
            box);
        empty->setObjectName(QStringLiteral("muted"));
        empty->setWordWrap(true);
        layout->addWidget(empty);
        return box;
    }

    auto* list = new QListWidget(box);
    list->setAccessibleName(tr("Recently executed algorithms"));
    for (const RecentAlgorithms::Entry& entry : entries) {
        auto* item = new QListWidgetItem(entry.name);
        item->setData(Qt::UserRole, entry.section);
        item->setToolTip(tr("Open the %1 section").arg(entry.name));
        list->addItem(item);
    }
    connect(list, &QListWidget::itemClicked, this, [this](QListWidgetItem* item) {
        emit sectionRequested(item->data(Qt::UserRole).toInt());
    });
    layout->addWidget(list);
    return box;
}

QLayout* DashboardPage::makeQuickAccess() {
    auto* wrap = new QVBoxLayout;
    auto* title = new QLabel(tr("Quick access"), this);
    title->setObjectName(QStringLiteral("sectionHeading"));
    wrap->addWidget(title);

    auto* grid = new QGridLayout;
    grid->setSpacing(12);
    const struct Card {
        const char* label;
        const char* tip;
        AppSection section;
    } cards[] = {
        {"Sorting Algorithms", "Open the sorting workspace", AppSection::Sorting},
        {"Searching Algorithms", "Open the searching workspace", AppSection::Searching},
        {"Graph Algorithms", "Open the graph workspace", AppSection::Graph},
        {"Data Structures", "Open stacks, queues, and trees", AppSection::DataStructures},
        {"Algorithm Comparison", "Open the comparison workspace", AppSection::Comparison},
    };
    for (int i = 0; i < 5; ++i) {
        auto* button = quickCard(tr(cards[i].label), tr(cards[i].tip), this);
        const int section = static_cast<int>(cards[i].section);
        connect(button, &QPushButton::clicked, this, [this, section] {
            emit sectionRequested(section);
        });
        grid->addWidget(button, i / 2, i % 2);
    }
    wrap->addLayout(grid);
    return wrap;
}

}  // namespace codeflow
