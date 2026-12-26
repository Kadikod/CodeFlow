#include "ui/GraphPage.h"

#include "ui/SectionIntro.h"

namespace codeflow {

GraphPage::GraphPage(QWidget* parent)
    : QWidget(parent) {
    buildSectionIntro(
        this,
        tr("Graph Algorithms"),
        tr("You will draw up to 30 vertices, connect them with positive integer weights, and run "
           "breadth-first search, depth-first search, or Dijkstra. The algorithms will read an "
           "adjacency list, not the pixels on the canvas."),
        tr("Scheduled for weeks 7 and 8. The graph editor and graph algorithms are not implemented yet."));
}

}  // namespace codeflow
