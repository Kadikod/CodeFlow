#include "services/RecentAlgorithms.h"

#include "core/AppSection.h"

#include <QList>

namespace codeflow {
namespace {
constexpr int kMaxRecent = 8;
}

RecentAlgorithms::RecentAlgorithms(QString storagePath)
    : storagePath_(std::move(storagePath)) {}

std::unique_ptr<QSettings> RecentAlgorithms::open() const {
    if (storagePath_.isEmpty()) {
        return std::make_unique<QSettings>(
            QSettings::IniFormat,
            QSettings::UserScope,
            QStringLiteral("CodeFlow"),
            QStringLiteral("CodeFlow"));
    }
    return std::make_unique<QSettings>(storagePath_, QSettings::IniFormat);
}

QList<RecentAlgorithms::Entry> RecentAlgorithms::entries() const {
    const QStringList raw = open()->value(QStringLiteral("history/recent")).toStringList();
    QList<Entry> result;
    for (const QString& line : raw) {
        const QStringList parts = line.split(QLatin1Char('\t'));
        if (parts.size() != 3 || parts.at(0).isEmpty() || parts.at(1).isEmpty()) {
            continue;
        }
        bool ok = false;
        const int section = parts.at(2).toInt(&ok);
        if (!ok || section < 0 || section >= static_cast<int>(AppSection::Count)) {
            continue;
        }
        result.push_back(Entry{parts.at(0), parts.at(1), section});
    }
    return result;
}

void RecentAlgorithms::record(const Entry& entry) {
    if (entry.id.isEmpty() || entry.name.isEmpty()) {
        return;
    }
    if (entry.id.contains(QLatin1Char('\t')) || entry.name.contains(QLatin1Char('\t'))) {
        return;
    }
    if (entry.section < 0 || entry.section >= static_cast<int>(AppSection::Count)) {
        return;
    }

    QList<Entry> all = entries();
    for (int i = all.size() - 1; i >= 0; --i) {
        if (all.at(i).id == entry.id) {
            all.removeAt(i);
        }
    }
    all.prepend(entry);
    while (all.size() > kMaxRecent) {
        all.removeLast();
    }

    QStringList raw;
    for (const Entry& item : all) {
        raw.push_back(item.id + QLatin1Char('\t') + item.name + QLatin1Char('\t') + QString::number(item.section));
    }
    std::unique_ptr<QSettings> settings = open();
    settings->setValue(QStringLiteral("history/recent"), raw);
    settings->sync();
}

}  // namespace codeflow
