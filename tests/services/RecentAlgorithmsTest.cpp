#include "services/RecentAlgorithms.h"

#include <gtest/gtest.h>

#include <QSettings>
#include <QTemporaryDir>

namespace {

TEST(RecentAlgorithmsTest, StoresReadsAndSkipsMalformedLines) {
    QTemporaryDir directory;
    ASSERT_TRUE(directory.isValid());
    const QString path = directory.filePath(QStringLiteral("recent.ini"));

    codeflow::RecentAlgorithms store(path);
    EXPECT_TRUE(store.entries().isEmpty());
    store.record({QString(), QStringLiteral("Missing id"), 1});
    store.record({QStringLiteral("bad"), QStringLiteral("Out of range"), 99});
    EXPECT_TRUE(store.entries().isEmpty());

    store.record({QStringLiteral("bubble-sort"), QStringLiteral("Bubble Sort"), 1});
    store.record({QStringLiteral("merge-sort"), QStringLiteral("Merge Sort"), 1});
    store.record({QStringLiteral("bubble-sort"), QStringLiteral("Bubble Sort"), 1});

    codeflow::RecentAlgorithms loaded(path);
    ASSERT_EQ(loaded.entries().size(), 2);
    EXPECT_EQ(loaded.entries().at(0).id, QStringLiteral("bubble-sort"));
    EXPECT_EQ(loaded.entries().at(1).name, QStringLiteral("Merge Sort"));

    QSettings settings(path, QSettings::IniFormat);
    settings.setValue(
        QStringLiteral("history/recent"),
        QStringList{QStringLiteral("ok\tBubble Sort\t1"), QStringLiteral("broken"), QStringLiteral("bad\tName\t99")});
    settings.sync();

    codeflow::RecentAlgorithms repaired(path);
    ASSERT_EQ(repaired.entries().size(), 1);
    EXPECT_EQ(repaired.entries().at(0).id, QStringLiteral("ok"));
}

TEST(RecentAlgorithmsTest, KeepsTheEightMostRecentEntries) {
    QTemporaryDir directory;
    ASSERT_TRUE(directory.isValid());
    codeflow::RecentAlgorithms store(directory.filePath(QStringLiteral("recent.ini")));
    for (int i = 0; i < 9; ++i) {
        store.record({QStringLiteral("id%1").arg(i), QStringLiteral("Name %1").arg(i), 1});
    }
    const auto entries = store.entries();
    ASSERT_EQ(entries.size(), 8);
    EXPECT_EQ(entries.first().id, QStringLiteral("id8"));
    EXPECT_EQ(entries.last().id, QStringLiteral("id1"));
}

}  // namespace
