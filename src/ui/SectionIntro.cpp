#include "ui/SectionIntro.h"

#include <QLabel>
#include <QVBoxLayout>

namespace codeflow {

void buildSectionIntro(QWidget* page, const QString& title, const QString& body, const QString& milestone) {
    auto* layout = new QVBoxLayout(page);
    layout->setContentsMargins(28, 24, 28, 24);
    layout->setSpacing(12);

    auto* heading = new QLabel(title, page);
    heading->setObjectName(QStringLiteral("pageTitle"));
    heading->setWordWrap(true);

    auto* summary = new QLabel(body, page);
    summary->setObjectName(QStringLiteral("bodyText"));
    summary->setWordWrap(true);
    summary->setTextInteractionFlags(Qt::TextSelectableByMouse);

    auto* status = new QLabel(milestone, page);
    status->setObjectName(QStringLiteral("milestone"));
    status->setWordWrap(true);

    layout->addWidget(heading);
    layout->addWidget(summary);
    layout->addWidget(status);
    layout->addStretch();
}

}  // namespace codeflow
