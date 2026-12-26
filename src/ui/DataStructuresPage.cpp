#include "ui/DataStructuresPage.h"

#include "ui/SectionIntro.h"

namespace codeflow {

DataStructuresPage::DataStructuresPage(QWidget* parent)
    : QWidget(parent) {
    buildSectionIntro(
        this,
        tr("Data Structures"),
        tr("Stack, circular queue, and binary search tree will accept one operation at a time. "
           "The queue is a fixed circular buffer of 20 slots. The tree rejects duplicates and "
           "deletes a two-child node by replacing it with its in-order successor."),
        tr("Scheduled for week 9. Stack, circular queue, and the binary search tree are not implemented yet."));
}

}  // namespace codeflow
