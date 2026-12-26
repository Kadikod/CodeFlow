#include "core/AlgorithmMetadata.h"

#include <gtest/gtest.h>

#include <set>
#include <string>

namespace {

TEST(AlgorithmMetadataTest, CatalogMatchesTheAssignment) {
    const auto& algorithms = codeflow::algorithmCatalog();
    EXPECT_EQ(algorithms.size(), 10u);
    EXPECT_EQ(codeflow::plannedAlgorithmCount(), 10);
    EXPECT_EQ(codeflow::implementedAlgorithmCount(), 0);

    const auto& structures = codeflow::structureCatalog();
    EXPECT_EQ(structures.size(), 4u);
    EXPECT_EQ(codeflow::plannedStructureCount(), 4);
    EXPECT_EQ(codeflow::implementedStructureCount(), 0);
}

TEST(AlgorithmMetadataTest, IdsAreUniqueAndNothingIsMarkedImplemented) {
    std::set<std::string> ids;
    for (const codeflow::AlgorithmMetadata& item : codeflow::algorithmCatalog()) {
        EXPECT_TRUE(ids.insert(std::string(item.id)).second) << item.id;
        EXPECT_FALSE(item.implemented) << item.id;
        EXPECT_EQ(codeflow::findAlgorithm(item.id), &item);
    }
    EXPECT_EQ(codeflow::findAlgorithm("not-an-algorithm"), nullptr);

    for (const codeflow::StructureMetadata& item : codeflow::structureCatalog()) {
        EXPECT_FALSE(item.implemented) << item.id;
    }
}

}  // namespace
