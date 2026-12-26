#pragma once

#include <QList>
#include <QSettings>
#include <QString>

#include <memory>

namespace codeflow {

// Local history of algorithms the user has executed.
// An empty store is the normal state until an algorithm actually runs.
class RecentAlgorithms {
public:
    struct Entry {
        QString id;
        QString name;
        int section = 0;
    };

    // An empty path uses the per-user CodeFlow settings file.
    explicit RecentAlgorithms(QString storagePath = {});

    QList<Entry> entries() const;
    void record(const Entry& entry);

private:
    std::unique_ptr<QSettings> open() const;

    QString storagePath_;
};

}  // namespace codeflow
