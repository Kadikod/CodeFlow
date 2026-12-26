#include "ui/SortingPage.h"

#include "ui/SectionIntro.h"

namespace codeflow {

SortingPage::SortingPage(QWidget* parent)
    : QWidget(parent) {
    buildSectionIntro(
        this,
        tr("Sorting Algorithms"),
        tr("Enter or generate an array, then watch Bubble Sort, Selection Sort, Insertion Sort, "
           "Merge Sort, or Quick Sort compare and rearrange it. Each bar will show a value, and the "
           "information panel will name the operation in words as well as color."),
        tr("Scheduled for weeks 4 and 5. No sorting algorithm is implemented in this build."));
}

}  // namespace codeflow
