#include "ui/SearchingPage.h"

#include "ui/SectionIntro.h"

namespace codeflow {

SearchingPage::SearchingPage(QWidget* parent)
    : QWidget(parent) {
    buildSectionIntro(
        this,
        tr("Searching Algorithms"),
        tr("Linear Search walks the array from the left. Binary Search needs sorted input: CodeFlow "
           "will warn you and ask before sorting, and it will keep a copy of the original values. "
           "Duplicate targets resolve to the first match."),
        tr("Scheduled for week 6. Linear Search and Binary Search are not implemented in this build."));
}

}  // namespace codeflow
