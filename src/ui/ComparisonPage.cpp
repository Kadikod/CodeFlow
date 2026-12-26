#include "ui/ComparisonPage.h"

#include "ui/SectionIntro.h"

namespace codeflow {

ComparisonPage::ComparisonPage(QWidget* parent)
    : QWidget(parent) {
    buildSectionIntro(
        this,
        tr("Algorithm Comparison"),
        tr("Choose two or more sorting algorithms, give each an independent copy of the same array, "
           "and compare comparisons, swaps, writes, and the median of at least five timed runs. "
           "The original array stays unchanged."),
        tr("Scheduled for week 10. Comparison and benchmarking are not implemented in this build."));
}

}  // namespace codeflow
