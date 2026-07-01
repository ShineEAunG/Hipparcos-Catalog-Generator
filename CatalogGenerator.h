#pragma once

#include <string>
#include <vector>

struct CatalogStar
{
    int hip;

    double ra_deg;
    double dec_deg;
    double magnitude;

    double x;
    double y;
    double z;
};

std::vector<CatalogStar> LoadHipparcosCatalog(
    const std::string& fileName,
    double magnitudeLimit
);

std::string SaveCatalogBinary(
    const std::vector<CatalogStar>& stars,
    const std::string& outputFile
);

std::vector<CatalogStar> LoadCatalogBinary(
    const std::string& inputFile
);